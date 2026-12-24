//
// Port-local RT64 GBI implementation for Rareware F3DJFG (Jet Force Gemini)
//

#include "rt64_gbi_f3djfg.hpp"
#include "port/modern_camera.h"
#include "rt64_context.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "common/rt64_common.h"
#include "gbi/rt64_f3d.h"
#include "gbi/rt64_gbi_extended.h"
#include "gbi/rt64_gbi_f3d.h"
#include "gbi/rt64_gbi_rdp.h"
#include "hle/rt64_interpreter.h"
#include "hle/rt64_rdp.h"
#include "hle/rt64_state.h"

namespace RT64 {
    namespace GBI_F3DJFG {
        namespace {
            struct JfgGbiState {
                std::array<hlslpp::float4x4, 8> matrices{};
                std::array<hlslpp::float4x4, 8> modelMatrices{};
                std::array<bool, 8> isProjSlot{};
                std::array<bool, 8> hasModelMatrix{};
                std::array<uint32_t, 8> mtxRdramAddrs{};
                uint32_t activeSlot = 0;
                uint32_t dmaOffsetMtx = 0;
                uint32_t dmaOffsetVtx = 0;
                uint32_t billboard = 0;
                hlslpp::float4 vtx0Transformed{0.0f, 0.0f, 0.0f, 1.0f};
                std::array<uint16_t, 64> texOffsetTable{};
                uint32_t texOffsetCount = 0;
                uint32_t texOffsetIdx = 0;
                bool texOffsetEnabled = false;
                bool pendingOrthoWide = false;
                uint32_t fpBoneMask = 0xFFFFFFFFU;
                std::array<int32_t, 8> slotBoneIdx{};
                std::array<uint8_t, RSP_MAX_VERTICES> vtxBoneHidden{};
                bool pauseBorderActive = false;
                uint32_t pauseBorderDefIdx = 0U;
                bool pauseBorderLogged = false;
                float pauseBorderShiftX = 0.0f;
                std::array<int16_t, RSP_MAX_VERTICES> pauseBorderOrigX{};
                bool hudInstrumentsActive = false;
                bool hudDiagLogged = false;
                int hudDiagCount = 0;
            };

            thread_local JfgGbiState tlState;
            std::atomic<int> g_diag_frames_left{0};
            thread_local bool tlDiagActive = false;
            thread_local int tlDiagIdx = 0;

            bool diagEnabled(void) {
                static const bool s_env = (std::getenv("JFG_DIAG_RENDER") != nullptr && std::getenv("JFG_DIAG_RENDER")[0] == '1');
                return s_env && tlDiagActive;
            }

            inline uint8_t readRdramU8(const State *state, uint32_t addr) {
                return state->RDRAM[(addr & RDRAMSize) ^ 3U];
            }

            inline uint16_t readRdramU16(const State *state, uint32_t addr) {
                return (static_cast<uint16_t>(readRdramU8(state, addr)) << 8) |
                       static_cast<uint16_t>(readRdramU8(state, addr + 1));
            }

            inline int16_t readRdramS16(const State *state, uint32_t addr) {
                return static_cast<int16_t>(readRdramU16(state, addr));
            }

            inline uint32_t readRdramU32(const State *state, uint32_t addr) {
                return (static_cast<uint32_t>(readRdramU8(state, addr)) << 24) |
                       (static_cast<uint32_t>(readRdramU8(state, addr + 1)) << 16) |
                       (static_cast<uint32_t>(readRdramU8(state, addr + 2)) << 8) |
                       static_cast<uint32_t>(readRdramU8(state, addr + 3));
            }

            void syncActiveMatrixToRsp(RSP *rsp) {
                const uint32_t slot = tlState.activeSlot & 7U;
                if (slot == 0U && tlState.isProjSlot[0]) {
                    rsp->modelMatrixStack[rsp->modelMatrixStackSize - 1] = hlslpp::float4x4::identity();
                    rsp->modelViewProjChanged = true;
                    rsp->modelViewProjInserted = false;
                } else if (tlState.hasModelMatrix[slot]) {
                    rsp->matrixCommon(tlState.modelMatrices[slot], tlState.mtxRdramAddrs[slot], 0x02U /* G_MTX_MODELVIEW | G_MTX_LOAD */);
                    rsp->modelViewProjInserted = false;
                } else {
                    rsp->modelViewProjMatrix = tlState.matrices[slot];
                    rsp->modelViewProjInserted = true;
                    rsp->modelViewProjChanged = false;
                }
            }

            float getLiveWideScale(void) {
                int vw = 1280, vh = 720;
                JfgRenderer_GetLiveClientSize(&vw, &vh);
                const float aspect = (vh > 0) ? (static_cast<float>(vw) / static_cast<float>(vh)) : (4.0f / 3.0f);
                return std::max(1.0f, aspect / (4.0f / 3.0f));
            }

            void applyHudRectAnchor(int32_t &ulx, int32_t &lrx, int32_t fbW, ExtendedAlignment &align) {
                if (!tlState.hudInstrumentsActive) {
                    return;
                }
                const float wideScale = getLiveWideScale();
                if (wideScale <= 1.001f) {
                    return;
                }
                const float cx = 0.5f * static_cast<float>(ulx + lrx) / 4.0f;
                if (cx < static_cast<float>(fbW) * 0.42f) {
                    align.leftOrigin = G_EX_ORIGIN_LEFT;
                    align.rightOrigin = G_EX_ORIGIN_LEFT;
                } else if (cx > static_cast<float>(fbW) * 0.58f) {
                    align.leftOrigin = G_EX_ORIGIN_RIGHT;
                    align.rightOrigin = G_EX_ORIGIN_RIGHT;
                    ulx -= fbW * 4;
                    lrx -= fbW * 4;
                }
            }

            void getFbDims(State *state, int32_t &outFbW, int32_t &outFbH) {
                const int workloadCursor = state->ext.workloadQueue->writeCursor;
                const Workload &workload = state->ext.workloadQueue->workloads[workloadCursor];
                const FramebufferPair &fbPair = workload.fbPairs[workload.currentFramebufferPairIndex()];
                const uint16_t rawW = fbPair.colorImage.width;
                outFbW = (rawW >= 160U && rawW <= 1024U) ? static_cast<int32_t>(rawW) : 320;
                outFbH = (outFbW == 448) ? 336 : 240;
            }

            void endPendingOrthoWide(State *state, RSP *rsp) {
                if (!tlState.pendingOrthoWide) {
                    return;
                }
                state->flush();
                state->rdp->popScissor();
                rsp->popMatrixId(1, true /* proj */);
                rsp->projectionMatrixChanged = true;
                tlState.pendingOrthoWide = false;
            }

            void jfgMatrix(State *state, DisplayList **dl) {
                RSP *rsp = state->rsp.get();
                endPendingOrthoWide(state, rsp);
                const uint8_t flags = static_cast<uint8_t>((*dl)->p0(16, 8));
                const uint32_t segAddr = (*dl)->w1;
                const uint32_t rdramAddr = (rsp->fromSegmented(segAddr) + tlState.dmaOffsetMtx) & 0x00FFFFF8U;
                const auto *fixedMtx = reinterpret_cast<const FixedMatrix *>(state->fromRDRAM(rdramAddr));
                const hlslpp::float4x4 mat = fixedMtx->toMatrix4x4();

                const uint32_t dstSlot = flags & 7U;
                const bool doMul = (flags & 0x80U) != 0U;
                const uint32_t srcSlot = (flags >> 3U) & 7U;

                tlState.mtxRdramAddrs[dstSlot] = rdramAddr;
                tlState.slotBoneIdx[dstSlot] = (tlState.dmaOffsetMtx != 0U)
                    ? static_cast<int32_t>((segAddr & 0x00FFFFFFU) >> 6U)
                    : -1;

                if (doMul) {
                    tlState.matrices[dstSlot] = hlslpp::mul(mat, tlState.matrices[srcSlot]);
                    tlState.isProjSlot[dstSlot] = false;
                    if (srcSlot == 0U && tlState.isProjSlot[0]) {
                        tlState.modelMatrices[dstSlot] = mat;
                        tlState.hasModelMatrix[dstSlot] = true;
                    } else {
                        tlState.hasModelMatrix[dstSlot] = false;
                    }
                    tlState.activeSlot = dstSlot;
                    syncActiveMatrixToRsp(rsp);
                } else {
                    hlslpp::float4x4 storeMat = mat;
                    if (dstSlot == 0U) {
                        const bool isPureOrtho =
                            (std::fabs(static_cast<float>(mat[0][3])) < 1e-4f) &&
                            (std::fabs(static_cast<float>(mat[1][3])) < 1e-4f) &&
                            (std::fabs(static_cast<float>(mat[2][3])) < 1e-4f) &&
                            (static_cast<float>(mat[3][3]) > 1e-4f);
                        if (isPureOrtho && std::fabs(static_cast<float>(mat[3][3]) - 1.0f) > 1e-5f) {
                            const float invW = 1.0f / static_cast<float>(mat[3][3]);
                            storeMat = mat * invW;
                            storeMat[0][3] = 0.0f;
                            storeMat[1][3] = 0.0f;
                            storeMat[2][3] = 0.0f;
                            storeMat[3][3] = 1.0f;
                        }
                    }
                    tlState.matrices[dstSlot] = storeMat;
                    tlState.hasModelMatrix[dstSlot] = false;
                    tlState.activeSlot = dstSlot;
                    if (dstSlot == 0U) {
                        tlState.isProjSlot[0] = true;
                        rsp->matrixCommon(storeMat, rdramAddr, 0x03U /* G_MTX_PROJECTION | G_MTX_LOAD */);
                        rsp->modelMatrixStack[rsp->modelMatrixStackSize - 1] = hlslpp::float4x4::identity();
                        rsp->modelViewProjChanged = true;
                        rsp->modelViewProjInserted = false;
                        if (diagEnabled()) {
                            const float m00 = static_cast<float>(storeMat[0][0]);
                            const float m11 = static_cast<float>(storeMat[1][1]);
                            const float m22 = static_cast<float>(storeMat[2][2]);
                            const float m33 = static_cast<float>(storeMat[3][3]);
                            const float m32 = static_cast<float>(storeMat[3][2]);
                            const float m23 = static_cast<float>(storeMat[2][3]);
                            const auto &vp = rsp->viewportStack[rsp->viewportStackSize - 1];
                            std::fprintf(stderr, "[DIAG#%d MTX_PROJ] m00=%.4f m11=%.4f m22=%.4f m23=%.4f m32=%.4f m33=%.4f | vp_scale=(%.1f,%.1f) vp_trans=(%.1f,%.1f)\n",
                                         tlDiagIdx, m00, m11, m22, m23, m32, m33,
                                         static_cast<float>(vp.scale.x), static_cast<float>(vp.scale.y),
                                         static_cast<float>(vp.translate.x), static_cast<float>(vp.translate.y));
                        }
                    } else {
                        tlState.isProjSlot[dstSlot] = false;
                        syncActiveMatrixToRsp(rsp);
                    }
                }
            }

            void jfgSetTexOffsetTable(State *state, DisplayList **dl) {
                uint32_t count = (*dl)->p0(0, 16) >> 1U;
                if (count == 0U) {
                    count = 40U;
                } else if (count > 64U) {
                    count = 64U;
                }
                const uint32_t rdramAddr = state->rsp->fromSegmented((*dl)->w1) & 0x00FFFFFFU;
                for (uint32_t i = 0; i < count; i++) {
                    tlState.texOffsetTable[i] = readRdramU16(state, rdramAddr + i * 2U);
                }
                tlState.texOffsetCount = count;
                tlState.texOffsetIdx = 0;
                tlState.texOffsetEnabled = true;
            }

            void jfgDmaOffsets(State * /*state*/, DisplayList **dl) {
                tlState.dmaOffsetMtx = (*dl)->w0 & 0x00FFFFFFU;
                tlState.dmaOffsetVtx = (*dl)->w1 & 0x00FFFFFFU;
                tlState.texOffsetEnabled = false;
            }

            void jfgVertex(State *state, DisplayList **dl) {
                RSP *rsp = state->rsp.get();
                endPendingOrthoWide(state, rsp);
                uint32_t count = (*dl)->p0(19, 5);
                if (count == 0U) {
                    count = 32U;
                }
                const uint32_t dstIndex = (*dl)->p0(9, 7);
                if (dstIndex >= RSP_MAX_VERTICES || (dstIndex + count) > RSP_MAX_VERTICES) {
                    return;
                }

                const uint32_t rdramAddr = (rsp->fromSegmented((*dl)->w1) + tlState.dmaOffsetVtx) & 0x00FFFFFFU;
                const int32_t activeBone = tlState.slotBoneIdx[tlState.activeSlot & 7U];
                const uint8_t hideVtx = (tlState.fpBoneMask != 0xFFFFFFFFU && activeBone >= 0 && activeBone < 32 &&
                                         ((tlState.fpBoneMask & (1U << activeBone)) == 0U)) ? 1U : 0U;
                float pbShiftX = 0.0f;
                if (tlState.pauseBorderActive) {
                    int vw = 1280, vh = 720;
                    JfgRenderer_GetLiveClientSize(&vw, &vh);
                    const float aspect = (vh > 0) ? (static_cast<float>(vw) / static_cast<float>(vh)) : (4.0f / 3.0f);
                    const float wideScale = std::max(1.0f, aspect / (4.0f / 3.0f));
                    pbShiftX = 446.0f * (wideScale - 1.0f);
                    tlState.pauseBorderShiftX = pbShiftX;
                }
                for (uint32_t i = 0; i < count; i++) {
                    tlState.vtxBoneHidden[dstIndex + i] = hideVtx;
                    const uint32_t base = rdramAddr + i * 10U;
                    RSP::Vertex &v = rsp->vertices[dstIndex + i];
                    int16_t vx = readRdramS16(state, base + 0U);
                    tlState.pauseBorderOrigX[dstIndex + i] = vx;
                    if (tlState.pauseBorderActive && pbShiftX > 0.5f) {
                        if (vx >= 295) {
                            vx = static_cast<int16_t>(std::clamp<int32_t>(
                                static_cast<int32_t>(std::lround(static_cast<float>(vx) + pbShiftX)), -32767, 32767));
                        } else if (vx <= -295) {
                            vx = static_cast<int16_t>(std::clamp<int32_t>(
                                static_cast<int32_t>(std::lround(static_cast<float>(vx) - pbShiftX)), -32767, 32767));
                        }
                    }
                    v.x = vx;
                    v.y = readRdramS16(state, base + 2U);
                    v.z = readRdramS16(state, base + 4U);
                    v.flag = 0;
                    v.s = 0;
                    v.t = 0;
                    v.color.r = readRdramU8(state, base + 6U);
                    v.color.g = readRdramU8(state, base + 7U);
                    v.color.b = readRdramU8(state, base + 8U);
                    v.color.a = readRdramU8(state, base + 9U);
                }

                const int workloadCursor = state->ext.workloadQueue->writeCursor;
                Workload &workload = state->ext.workloadQueue->workloads[workloadCursor];
                const bool isBillboard = (tlState.billboard != 0U);
                int32_t fbW = 320;
                int32_t fbH = 240;
                getFbDims(state, fbW, fbH);
                const bool isTrue2DOrtho =
                    !isBillboard &&
                    tlState.isProjSlot[0] &&
                    (tlState.activeSlot == 0U) &&
                    !tlState.hasModelMatrix[0] &&
                    (rsp->getCurrentProjectionType() == Projection::Type::Orthographic) &&
                    (std::fabs(static_cast<float>(tlState.matrices[0][0][3])) < 1e-4f) &&
                    (std::fabs(static_cast<float>(tlState.matrices[0][1][3])) < 1e-4f) &&
                    (std::fabs(static_cast<float>(tlState.matrices[0][2][3])) < 1e-4f) &&
                    (std::fabs(static_cast<float>(tlState.matrices[0][3][2])) < 1e-4f);
                bool isFullscreenOrthoOverlay = false;
                if (isTrue2DOrtho && (count >= 4U)) {
                    const hlslpp::float4x4 &projM = tlState.matrices[0];
                    const interop::RSPViewport &vp = rsp->viewportStack[rsp->viewportStackSize - 1];
                    float minSX = 1e9f;
                    float maxSX = -1e9f;
                    for (uint32_t i = 0; i < count; i++) {
                        const RSP::Vertex &v = rsp->vertices[dstIndex + i];
                        const hlslpp::float4 p = hlslpp::mul(
                            hlslpp::float4(static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z), 1.0f),
                            projM);
                        const float w = (std::fabs(static_cast<float>(p.w)) > 1e-6f) ? static_cast<float>(p.w) : 1.0f;
                        const float sx = (static_cast<float>(p.x) / w) * static_cast<float>(vp.scale.x) + static_cast<float>(vp.translate.x);
                        minSX = std::min(minSX, sx);
                        maxSX = std::max(maxSX, sx);
                    }
                    isFullscreenOrthoOverlay = (minSX <= 2.0f) && (maxSX >= static_cast<float>(fbW) - 2.0f);
                }
                if (diagEnabled() && (isBillboard || isTrue2DOrtho)) {
                    int16_t minX = rsp->vertices[dstIndex].x, maxX = minX;
                    int16_t minY = rsp->vertices[dstIndex].y, maxY = minY;
                    for (uint32_t i = 1; i < count; i++) {
                        minX = std::min(minX, rsp->vertices[dstIndex + i].x);
                        maxX = std::max(maxX, rsp->vertices[dstIndex + i].x);
                        minY = std::min(minY, rsp->vertices[dstIndex + i].y);
                        maxY = std::max(maxY, rsp->vertices[dstIndex + i].y);
                    }
                    const uint32_t slot = tlState.activeSlot & 7U;
                    const auto &mvpMat = isBillboard ? tlState.matrices[slot] : rsp->modelViewProjMatrix;
                    const char *ptName = isBillboard ? "BILLBOARD" : "ORTHO";
                    std::fprintf(stderr, "[DIAG#%d VTX] %s slot=%u hasM=%d proj0=%d wideOvl=%d cnt=%u dst=%u x=[%d..%d] y=[%d..%d] col0=(%u,%u,%u,%u) mvp_diag=(%.3f,%.3f,%.3f,%.3f)\n",
                                 tlDiagIdx, ptName, slot, tlState.hasModelMatrix[slot] ? 1 : 0, tlState.isProjSlot[0] ? 1 : 0,
                                 isFullscreenOrthoOverlay ? 1 : 0, count, dstIndex, minX, maxX, minY, maxY,
                                 rsp->vertices[dstIndex].color.r, rsp->vertices[dstIndex].color.g,
                                 rsp->vertices[dstIndex].color.b, rsp->vertices[dstIndex].color.a,
                                 static_cast<float>(mvpMat[0][0]), static_cast<float>(mvpMat[1][1]),
                                 static_cast<float>(mvpMat[2][2]), static_cast<float>(mvpMat[3][3]));
                }
                if (isFullscreenOrthoOverlay) {
                    state->flush();
                    RDP *rdp = state->rdp.get();
                    const FramebufferPair &fbPair = workload.fbPairs[workload.currentFramebufferPairIndex()];
                    const FixedRect curScissor = rdp->scissorRectStack[rdp->scissorStackSize - 1];
                    const uint8_t curScissorMode = rdp->scissorModeStack[rdp->scissorStackSize - 1];
                    int32_t wideUlx = curScissor.ulx;
                    int32_t wideUly = curScissor.uly;
                    int32_t wideLrx = curScissor.lrx;
                    int32_t wideLry = curScissor.lry;
                    if (!fbPair.scissorRect.isNull()) {
                        wideUlx = std::min(wideUlx, fbPair.scissorRect.ulx);
                        wideUly = std::min(wideUly, fbPair.scissorRect.uly);
                        wideLrx = std::max(wideLrx, fbPair.scissorRect.lrx);
                        wideLry = std::max(wideLry, fbPair.scissorRect.lry);
                    }
                    const int32_t colorWidthFx = fbW * 4;
                    if (colorWidthFx > wideLrx) {
                        wideLrx = colorWidthFx;
                    }
                    const int32_t colorHeightFx = fbH * 4;
                    if (wideUly == 0 && wideLry >= (fbH - 2) * 4 && colorHeightFx > wideLry) {
                        wideLry = colorHeightFx;
                    }
                    rdp->pushScissor();
                    rdp->setScissor(curScissorMode, wideUlx, wideUly, wideLrx, wideLry);
                    rsp->matrixId(
                        0x4A464756U /* 'JFGV' */,
                        true /* push */,
                        true /* proj */,
                        false /* decompose */,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_COMPONENT_SKIP,
                        G_EX_ORDER_LINEAR,
                        G_EX_ASPECT_STRETCH,
                        G_EX_EDIT_NONE,
                        false /* idIsAddress */,
                        false /* editGroup */);
                    rsp->projectionMatrixChanged = true;
                    tlState.pendingOrthoWide = true;
                }

                if (rsp->extended.modelMatrixIdStackChanged) {
                    const int stackIndex = rsp->extended.modelMatrixIdStackSize - 1;
                    rsp->extended.curModelMatrixIdGroupIndex = int(workload.drawData.transformGroups.size());
                    workload.drawData.transformGroups.emplace_back(rsp->extended.modelMatrixIdStack[stackIndex]);
                    rsp->extended.modelMatrixIdStackChanged = false;
                }

                auto &worldTransforms = workload.drawData.worldTransforms;
                auto &worldTransformGroups = workload.drawData.worldTransformGroups;
                auto &worldTransformSegmentedAddresses = workload.drawData.worldTransformSegmentedAddresses;
                auto &worldTransformPhysicalAddresses = workload.drawData.worldTransformPhysicalAddresses;
                auto &worldTransformVertexIndices = workload.drawData.worldTransformVertexIndices;
                if (isBillboard) {
                    rsp->modelViewProjInserted = false;
                    rsp->modelViewProjChanged = false;
                    if (!rsp->projectionMatrixInversed) {
                        rsp->invViewProjMatrixStack[rsp->projectionMatrixStackSize - 1] =
                            hlslpp::inverse(rsp->viewProjMatrixStack[rsp->projectionMatrixStackSize - 1]);
                        rsp->projectionMatrixInversed = true;
                    }
                    rsp->curTransformIndex = static_cast<uint16_t>(worldTransforms.size());
                    worldTransforms.emplace_back(rsp->extended.viewProjMatrix);
                    const uint32_t phys = rsp->modelMatrixPhysicalAddressStack[rsp->modelMatrixStackSize - 1];
                    workload.physicalAddressTransformMap.emplace(phys, uint32_t(worldTransformGroups.size()));
                    worldTransformGroups.emplace_back(rsp->extended.curModelMatrixIdGroupIndex);
                    worldTransformSegmentedAddresses.emplace_back(
                        rsp->modelMatrixSegmentedAddressStack[rsp->modelMatrixStackSize - 1]);
                    worldTransformPhysicalAddresses.emplace_back(phys);
                    worldTransformVertexIndices.emplace_back(workload.drawData.vertexCount());
                } else {
                    const bool addWorldTransform = (rsp->modelViewProjChanged || rsp->modelViewProjInserted);
                    if (rsp->modelViewProjChanged) {
                        rsp->computeModelViewProj();
                        rsp->curTransformIndex = static_cast<uint16_t>(worldTransforms.size());
                        worldTransforms.emplace_back(
                            hlslpp::mul(rsp->modelMatrixStack[rsp->modelMatrixStackSize - 1], rsp->extended.viewProjMatrix));
                    } else if (rsp->modelViewProjInserted) {
                        rsp->modelViewProjInserted = false;
                        if (!rsp->projectionMatrixInversed) {
                            rsp->invViewProjMatrixStack[rsp->projectionMatrixStackSize - 1] =
                                hlslpp::inverse(rsp->viewProjMatrixStack[rsp->projectionMatrixStackSize - 1]);
                            rsp->projectionMatrixInversed = true;
                        }
                        rsp->curTransformIndex = static_cast<uint16_t>(worldTransforms.size());
                        worldTransforms.emplace_back(hlslpp::mul(
                            hlslpp::mul(rsp->modelViewProjMatrix, rsp->invViewProjMatrixStack[rsp->projectionMatrixStackSize - 1]),
                            rsp->extended.viewProjMatrix));
                    }

                    if (addWorldTransform) {
                        const uint32_t phys = rsp->modelMatrixPhysicalAddressStack[rsp->modelMatrixStackSize - 1];
                        workload.physicalAddressTransformMap.emplace(phys, uint32_t(worldTransformGroups.size()));
                        worldTransformGroups.emplace_back(rsp->extended.curModelMatrixIdGroupIndex);
                        worldTransformSegmentedAddresses.emplace_back(
                            rsp->modelMatrixSegmentedAddressStack[rsp->modelMatrixStackSize - 1]);
                        worldTransformPhysicalAddresses.emplace_back(phys);
                        worldTransformVertexIndices.emplace_back(workload.drawData.vertexCount());
                    }
                }

                if ((rsp->projectionIndex < 0) || rsp->projectionMatrixChanged || rsp->viewportChanged) {
                    state->flush();
                    rsp->addCurrentProjection(rsp->getCurrentProjectionType());
                }

                const uint32_t geometryMode = rsp->geometryModeStack[rsp->geometryModeStackSize - 1];
                const bool usesLighting = (geometryMode & G_LIGHTING) != 0U;
                if (usesLighting) {
                    if (rsp->lightsChanged) {
                        auto &rspLights = workload.drawData.rspLights;
                        rsp->vertexLightIndex = static_cast<uint32_t>(rspLights.size());
                        rsp->vertexLightCount = static_cast<uint32_t>(rsp->lightCount + 1);
                        for (int l = 0; l < rsp->lightCount + 1; l++) {
                            const RSP::Light &light = rsp->lights[l];
                            interop::RSPLight rspLight{};
                            rspLight.col = { light.dir.colr / 255.0f, light.dir.colg / 255.0f, light.dir.colb / 255.0f };
                            rspLight.colc = { light.dir.colcr / 255.0f, light.dir.colcg / 255.0f, light.dir.colcb / 255.0f };
                            rspLight.posDir = hlslpp::mul(
                                hlslpp::float3(static_cast<float>(light.dir.dirx),
                                               static_cast<float>(light.dir.diry),
                                               static_cast<float>(light.dir.dirz)),
                                rsp->extended.viewProjRotationMatrix);
                            rspLight.kc = 0;
                            rspLight.kl = 0;
                            rspLight.kq = 0;
                            rspLights.push_back(rspLight);
                        }
                        state->updateDrawStatusAttribute(DrawAttribute::Lights);
                        rsp->lightsChanged = false;
                    }
                    rsp->curLightIndex = rsp->vertexLightIndex;
                    rsp->curLightCount = rsp->vertexLightCount;
                } else {
                    rsp->curLightIndex = 0;
                    rsp->curLightCount = 0;
                }

                if ((geometryMode & G_FOG) != 0U) {
                    if (rsp->fogChanged) {
                        rsp->vertexFogIndex = static_cast<uint32_t>(workload.drawData.rspFog.size());
                        workload.drawData.rspFog.emplace_back(rsp->fog);
                        rsp->fogChanged = false;
                    }
                    rsp->curFogIndex = rsp->vertexFogIndex + 1U;
                } else {
                    rsp->curFogIndex = 0;
                }

                rsp->curLookAtIndex = 0;

                auto &posFloats = workload.drawData.posFloats;
                auto &velFloats = workload.drawData.velFloats;
                auto &tcFloats = workload.drawData.tcFloats;
                auto &tcVelFloats = workload.drawData.tcVelFloats;
                auto &normColBytes = workload.drawData.normColBytes;
                auto &viewProjIndices = workload.drawData.viewProjIndices;
                auto &worldIndices = workload.drawData.worldIndices;
                auto &fogIndices = workload.drawData.fogIndices;
                auto &lightIndices = workload.drawData.lightIndices;
                auto &lightCounts = workload.drawData.lightCounts;
                auto &lookAtIndices = workload.drawData.lookAtIndices;
                auto &posTransformed = workload.drawData.posTransformed;
                auto &posScreen = workload.drawData.posScreen;

                const hlslpp::float4x4 &mvp = isBillboard
                    ? tlState.matrices[tlState.activeSlot & 7U]
                    : rsp->modelViewProjMatrix;
                const hlslpp::float4x4 &invViewProj = rsp->invViewProjMatrixStack[rsp->projectionMatrixStackSize - 1];
                const interop::RSPViewport &viewport = rsp->viewportStack[rsp->viewportStackSize - 1];
                const uint32_t baseGlobal = workload.drawData.vertexCount();

                float hudShiftNdc = 0.0f;
                bool hudUseAffine2x2 = false;
                float hudInvM11 = 0.0f;
                float hudInvNegM01 = 0.0f;
                float hudInvDet2 = 1.0f;
                hlslpp::float4x4 hudInvMvp = hlslpp::float4x4::identity();
                if (tlState.hudInstrumentsActive && !isBillboard) {
                    const float wideScale = getLiveWideScale();
                    if (wideScale > 1.001f) {
                        float minSX = 1e9f, maxSX = -1e9f;
                        for (uint32_t i = 0; i < count; i++) {
                            const RSP::Vertex &v = rsp->vertices[dstIndex + i];
                            const hlslpp::float4 p = hlslpp::mul(
                                hlslpp::float4(static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z), 1.0f),
                                mvp);
                            const float w = (std::fabs(static_cast<float>(p.w)) > 1e-6f) ? static_cast<float>(p.w) : 1.0f;
                            const float sx = (static_cast<float>(p.x) / w) * static_cast<float>(viewport.scale.x) + static_cast<float>(viewport.translate.x);
                            minSX = std::min(minSX, sx);
                            maxSX = std::max(maxSX, sx);
                        }
                        const bool isFull = (minSX <= 2.0f && maxSX >= static_cast<float>(fbW) - 2.0f);
                        int side = 0;
                        if (!isFull) {
                            const float cx = 0.5f * (minSX + maxSX);
                            if (cx < static_cast<float>(fbW) * 0.42f) side = -1;
                            else if (cx > static_cast<float>(fbW) * 0.58f) side = 1;
                        }
                        if (side != 0) {
                            hudShiftNdc = static_cast<float>(side) * (wideScale - 1.0f);
                            const bool isAffineW =
                                (std::fabs(static_cast<float>(mvp[0][3])) < 1e-4f) &&
                                (std::fabs(static_cast<float>(mvp[1][3])) < 1e-4f) &&
                                (std::fabs(static_cast<float>(mvp[2][3])) < 1e-4f);
                            const float m00 = static_cast<float>(mvp[0][0]);
                            const float m01 = static_cast<float>(mvp[0][1]);
                            const float m10 = static_cast<float>(mvp[1][0]);
                            const float m11 = static_cast<float>(mvp[1][1]);
                            const float det2 = m00 * m11 - m10 * m01;
                            if (isAffineW && std::fabs(det2) > 1e-9f) {
                                hudUseAffine2x2 = true;
                                hudInvM11 = m11;
                                hudInvNegM01 = -m01;
                                hudInvDet2 = det2;
                            } else {
                                hudInvMvp = hlslpp::inverse(mvp);
                            }
                        }
                    }
                }

                for (uint32_t i = 0; i < count; i++) {
                    const uint32_t idx = dstIndex + i;
                    const RSP::Vertex &v = rsp->vertices[idx];
                    hlslpp::float4 tfPos;
                    hlslpp::float4 objPos(static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z), 1.0f);
                    if (isBillboard) {
                        tfPos = hlslpp::mul(
                            hlslpp::float4(static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z), 0.0f),
                            mvp) + tlState.vtx0Transformed;
                        const hlslpp::float4 worldPos4 = hlslpp::mul(tfPos, invViewProj);
                        const float invW = static_cast<float>(worldPos4.w);
                        objPos = (std::fabs(invW) > 1e-6f) ? (worldPos4 / invW) : worldPos4;
                    } else {
                        tfPos = hlslpp::mul(objPos, mvp);
                        if (hudShiftNdc != 0.0f) {
                            const float dcx = hudShiftNdc * static_cast<float>(tfPos.w);
                            tfPos.x = static_cast<float>(tfPos.x) + dcx;
                            if (hudUseAffine2x2) {
                                objPos.x = static_cast<float>(objPos.x) + (hudInvM11 * dcx) / hudInvDet2;
                                objPos.y = static_cast<float>(objPos.y) + (hudInvNegM01 * dcx) / hudInvDet2;
                            } else {
                                const hlslpp::float4 newObj4 = hlslpp::mul(tfPos, hudInvMvp);
                                const float ow = static_cast<float>(newObj4.w);
                                if (std::isfinite(static_cast<float>(newObj4.x)) &&
                                    std::isfinite(static_cast<float>(newObj4.y)) &&
                                    std::isfinite(static_cast<float>(newObj4.z)) &&
                                    std::isfinite(ow) && std::fabs(ow) > 1e-6f) {
                                    objPos = newObj4 / ow;
                                }
                            }
                        }
                        if (idx == 0U) {
                            tlState.vtx0Transformed = tfPos;
                        }
                    }

                    posFloats.emplace_back(objPos.x);
                    posFloats.emplace_back(objPos.y);
                    posFloats.emplace_back(objPos.z);
                    velFloats.emplace_back(0.0f);
                    velFloats.emplace_back(0.0f);
                    velFloats.emplace_back(0.0f);
                    normColBytes.emplace_back(v.color.r);
                    normColBytes.emplace_back(v.color.g);
                    normColBytes.emplace_back(v.color.b);
                    normColBytes.emplace_back(v.color.a);
                    tcFloats.emplace_back(0.0f);
                    tcFloats.emplace_back(0.0f);
                    tcVelFloats.emplace_back(0.0f);
                    tcVelFloats.emplace_back(0.0f);
                    viewProjIndices.emplace_back(rsp->curViewProjIndex);
                    worldIndices.emplace_back(rsp->curTransformIndex);
                    fogIndices.emplace_back(rsp->curFogIndex);
                    lightIndices.emplace_back(rsp->curLightIndex);
                    lightCounts.emplace_back(rsp->curLightCount);
                    lookAtIndices.emplace_back(rsp->curLookAtIndex);
                    posTransformed.emplace_back(tfPos);
                    posScreen.emplace_back(
                        (tfPos.xyz / hlslpp::float3(tfPos.w, -tfPos.w, tfPos.w)) * viewport.scale + viewport.translate);
                    rsp->indices[idx] = baseGlobal + i;
                    rsp->used[idx] = false;
                }
            }

            void jfgDmaTri(State *state, DisplayList **dl) {
                RSP *rsp = state->rsp.get();
                const uint32_t count = (*dl)->p0(20, 4) + 1U;
                const uint32_t addr = rsp->fromSegmented((*dl)->w1) & 0x00FFFFFFU;
                const uint32_t savedGeom = rsp->geometryModeStack[rsp->geometryModeStackSize - 1];

                for (uint32_t i = 0; i < count; i++) {
                    const uint32_t entry = addr + i * 16U;
                    const uint8_t flags = readRdramU8(state, entry + 0U);
                    const uint8_t v0 = readRdramU8(state, entry + 1U);
                    const uint8_t v1 = readRdramU8(state, entry + 2U);
                    const uint8_t v2 = readRdramU8(state, entry + 3U);
                    static_assert(RSP_MAX_VERTICES >= 256, "RSP_MAX_VERTICES must cover uint8_t vertex indices");
                    if (tlState.fpBoneMask != 0xFFFFFFFFU &&
                        (tlState.vtxBoneHidden[v0] || tlState.vtxBoneHidden[v1] || tlState.vtxBoneHidden[v2])) {
                        continue;
                    }

                    if ((flags & 0x40U) != 0U) {
                        rsp->clearGeometryMode(rsp->cullBothMask);
                    } else {
                        rsp->modifyGeometryMode(~rsp->cullBothMask, 0x00002000U /* F3D G_CULL_BACK */);
                    }

                    uint32_t st0 = readRdramU32(state, entry + 4U);
                    uint32_t st1 = readRdramU32(state, entry + 8U);
                    uint32_t st2 = readRdramU32(state, entry + 12U);
                    if (tlState.pauseBorderActive && tlState.pauseBorderShiftX > 0.5f) {
                        const int16_t ox[3] = {
                            tlState.pauseBorderOrigX[v0],
                            tlState.pauseBorderOrigX[v1],
                            tlState.pauseBorderOrigX[v2]
                        };
                        int outer_idx = -1;
                        bool has_inner = false;
                        for (int k = 0; k < 3; k++) {
                            if (std::abs(static_cast<int>(ox[k])) >= 295) outer_idx = k;
                            if (std::abs(static_cast<int>(ox[k])) <= 145) has_inner = true;
                        }
                        if (outer_idx >= 0 && has_inner) {
                            int16_t s[3] = {
                                static_cast<int16_t>(st0 >> 16),
                                static_cast<int16_t>(st1 >> 16),
                                static_cast<int16_t>(st2 >> 16)
                            };
                            const uint16_t t[3] = {
                                static_cast<uint16_t>(st0 & 0xFFFFU),
                                static_cast<uint16_t>(st1 & 0xFFFFU),
                                static_cast<uint16_t>(st2 & 0xFFFFU)
                            };
                            int best_a = 0, best_b = 1, best_dx = 0;
                            for (int a = 0; a < 3; a++) {
                                for (int b = a + 1; b < 3; b++) {
                                    const int adx = std::abs(static_cast<int>(ox[b]) - static_cast<int>(ox[a]));
                                    if (adx > best_dx) { best_dx = adx; best_a = a; best_b = b; }
                                }
                            }
                            if (best_dx >= 100) {
                                const float ds_dx = static_cast<float>(static_cast<int>(s[best_b]) - static_cast<int>(s[best_a])) /
                                                    static_cast<float>(static_cast<int>(ox[best_b]) - static_cast<int>(ox[best_a]));
                                const float outer_sign = (ox[outer_idx] > 0) ? 1.0f : -1.0f;
                                const float delta_s = -outer_sign * tlState.pauseBorderShiftX * ds_dx;
                                for (int k = 0; k < 3; k++) {
                                    if (std::abs(static_cast<int>(ox[k])) <= 145) {
                                        s[k] = static_cast<int16_t>(std::clamp<int32_t>(
                                            static_cast<int32_t>(std::lround(static_cast<float>(s[k]) + delta_s)),
                                            -32767, 32767));
                                    }
                                }
                                st0 = (static_cast<uint32_t>(static_cast<uint16_t>(s[0])) << 16) | t[0];
                                st1 = (static_cast<uint32_t>(static_cast<uint16_t>(s[1])) << 16) | t[1];
                                st2 = (static_cast<uint32_t>(static_cast<uint16_t>(s[2])) << 16) | t[2];
                            }
                        }
                    }
                    rsp->modifyVertex(v0, G_MWO_POINT_ST, st0);
                    rsp->modifyVertex(v1, G_MWO_POINT_ST, st1);
                    rsp->modifyVertex(v2, G_MWO_POINT_ST, st2);
                    rsp->drawIndexedTri(v0, v1, v2);
                }

                rsp->modifyGeometryMode(0U, savedGeom);
            }

            void runSubDl(State *state, DisplayList *subDl, int depth) {
                if (!state || !subDl || depth >= 18 || !state->ext.interpreter || !state->ext.interpreter->hleGBI) {
                    return;
                }
                DisplayList *cur = subDl;
                while (cur != nullptr && depth < 18) {
                    const uint8_t op = static_cast<uint8_t>(cur->w0 >> 24);
                    if (op == F3D_G_ENDDL) {
                        break;
                    }
                    if (op == F3D_G_DL) {
                        const uint32_t addr = state->rsp->fromSegmentedMasked(cur->w1);
                        auto *target = reinterpret_cast<DisplayList *>(state->fromRDRAM(addr));
                        if (cur->p0(16, 1) == 0U) {
                            runSubDl(state, target, depth + 1);
                            cur++;
                        } else {
                            cur = target;
                            depth++;
                        }
                        continue;
                    }
                    GBIFunction fn = state->ext.interpreter->hleGBI->map[op];
                    if (fn != nullptr) {
                        fn(state, &cur);
                    }
                    if (cur != nullptr) {
                        cur++;
                    }
                }
            }

            void jfgDmaDl(State *state, DisplayList **dl) {
                uint32_t count = (*dl)->p0(16, 8);
                if (count == 0U) {
                    count = (*dl)->p0(0, 16) >> 3U;
                }
                if (count == 0U || count > 256U || !state->ext.interpreter || !state->ext.interpreter->hleGBI) {
                    return;
                }
                const uint32_t addr = state->rsp->fromSegmented((*dl)->w1) & 0x00FFFFFFU;
                auto *sub = reinterpret_cast<DisplayList *>(state->fromRDRAM(addr));
                DisplayList *cur = sub;
                DisplayList *end = sub + count;
                while (cur != nullptr && cur < end) {
                    const uint8_t op = static_cast<uint8_t>(cur->w0 >> 24);
                    if (op == F3D_G_ENDDL) {
                        break;
                    }
                    if (op == F3D_G_DL) {
                        const uint32_t targetAddr = state->rsp->fromSegmentedMasked(cur->w1);
                        auto *target = reinterpret_cast<DisplayList *>(state->fromRDRAM(targetAddr));
                        runSubDl(state, target, 1);
                        if (cur->p0(16, 1) != 0U) {
                            break;
                        }
                        cur++;
                        continue;
                    }
                    GBIFunction fn = state->ext.interpreter->hleGBI->map[op];
                    if (fn != nullptr) {
                        fn(state, &cur);
                    }
                    if (cur != nullptr) {
                        cur++;
                    }
                }
            }

            void jfgMoveWord(State *state, DisplayList **dl) {
                const uint8_t type = static_cast<uint8_t>((*dl)->p0(0, 8));
                switch (type) {
                case 0x02U: /* G_MW_BILLBOARD */
                    if (tlState.billboard != 0U && (*dl)->w1 == 0U) {
                        syncActiveMatrixToRsp(state->rsp.get());
                    }
                    tlState.billboard = (*dl)->w1;
                    break;
                case 0x0AU: /* G_MW_MTX_SELECT */
                    tlState.activeSlot = ((*dl)->w1 >> 6U) & 7U;
                    syncActiveMatrixToRsp(state->rsp.get());
                    break;
                default:
                    GBI_F3D::moveWord(state, dl);
                    break;
                }
            }

            void jfgSetTextureImage(State *state, DisplayList **dl) {
                const uint8_t fmt = static_cast<uint8_t>((*dl)->p0(21, 3));
                const uint8_t siz = static_cast<uint8_t>((*dl)->p0(19, 2));
                const uint16_t width = static_cast<uint16_t>((*dl)->p0(0, 12) + 1U);
                uint32_t address = (*dl)->w1;
                if (tlState.texOffsetEnabled && tlState.texOffsetCount > 0U) {
                    address += static_cast<uint32_t>(tlState.texOffsetTable[tlState.texOffsetIdx % tlState.texOffsetCount]);
                    tlState.texOffsetIdx++;
                }
                state->rsp->setTextureImage(fmt, siz, width, address);
            }

            void jfgSetScissor(State *state, DisplayList **dl) {
                endPendingOrthoWide(state, state->rsp.get());
                const uint8_t mode = static_cast<uint8_t>((*dl)->p1(24, 2));
                const int32_t ulx = (*dl)->p0(12, 12);
                const int32_t uly = (*dl)->p0(0, 12);
                int32_t lrx = (*dl)->p1(12, 12);
                int32_t lry = (*dl)->p1(0, 12);

                int32_t fbW = 320;
                int32_t fbH = 240;
                getFbDims(state, fbW, fbH);
                if (ulx == 0 && lrx >= (fbW - 2) * 4 && lrx < fbW * 4) {
                    lrx = fbW * 4;
                }
                if (uly == 0 && lry >= (fbH - 2) * 4 && lry < fbH * 4) {
                    lry = fbH * 4;
                }

                if (diagEnabled()) {
                    std::fprintf(stderr, "[DIAG#%d SCISSOR] mode=%u (%d,%d)-(%d,%d) fbW=%d\n",
                                 tlDiagIdx, mode, ulx, uly, lrx, lry, fbW);
                }
                state->rdp->setScissor(mode, ulx, uly, lrx, lry);
            }

            void jfgFillRect(State *state, DisplayList **dl) {
                endPendingOrthoWide(state, state->rsp.get());
                int32_t ulx = (*dl)->p1(12, 12);
                int32_t uly = (*dl)->p1(0, 12);
                int32_t lrx = (*dl)->p0(12, 12);
                int32_t lry = (*dl)->p0(0, 12);

                int32_t fbW = 320;
                int32_t fbH = 240;
                getFbDims(state, fbW, fbH);
                if (ulx <= 4 && lrx >= (fbW - 4) * 4) {
                    ulx = 0;
                    lrx = 0; /* with G_EX_ORIGIN_RIGHT, lrx=0 maps to the exact right edge */
                    if (uly <= 4 && lry >= (fbH - 4) * 4) {
                        uly = 0;
                        lry = std::max(lry, fbH * 4);
                    }
                    ExtendedAlignment ext{};
                    ext.leftOrigin = G_EX_ORIGIN_LEFT;
                    ext.rightOrigin = G_EX_ORIGIN_RIGHT;
                    state->rdp->fillRect(ulx, uly, lrx, lry, ext);
                    return;
                }

                ExtendedAlignment hudAlign{};
                applyHudRectAnchor(ulx, lrx, fbW, hudAlign);
                if (diagEnabled()) {
                    std::fprintf(stderr, "[DIAG#%d FILLRECT] (%d,%d)-(%d,%d) cyc=%u\n",
                                 tlDiagIdx, ulx, uly, lrx, lry,
                                 static_cast<unsigned>(state->rdp->otherMode.cycleType()));
                }
                state->rdp->fillRect(ulx, uly, lrx, lry, hudAlign);
            }

            void jfgTexRectCommon(State *state, DisplayList **dl, bool flip) {
                endPendingOrthoWide(state, state->rsp.get());
                int32_t ulx = (*dl)->p1(12, 12);
                const int32_t uly = (*dl)->p1(0, 12);
                int32_t lrx = (*dl)->p0(12, 12);
                const int32_t lry = (*dl)->p0(0, 12);
                const uint8_t tile = static_cast<uint8_t>((*dl)->p1(24, 3));
                *dl = *dl + 1;

                const int16_t uls = static_cast<int16_t>((*dl)->p1(16, 16));
                const int16_t ult = static_cast<int16_t>((*dl)->p1(0, 16));
                *dl = *dl + 1;

                const int16_t dsdx = static_cast<int16_t>((*dl)->p1(16, 16));
                const int16_t dtdy = static_cast<int16_t>((*dl)->p1(0, 16));

                int32_t fbW = 320;
                int32_t fbH = 240;
                getFbDims(state, fbW, fbH);
                (void)fbH;
                if (ulx <= 4 && lrx >= (fbW - 2) * 4 && lrx < fbW * 4) {
                    ulx = 0;
                    lrx = fbW * 4;
                }

                ExtendedAlignment hudAlign{};
                applyHudRectAnchor(ulx, lrx, fbW, hudAlign);
                if (diagEnabled()) {
                    std::fprintf(stderr, "[DIAG#%d TEXRECT%s] (%d,%d)-(%d,%d)\n",
                                 tlDiagIdx, flip ? "_FLIP" : "", ulx, uly, lrx, lry);
                }
                state->rdp->drawTexRect(ulx, uly, lrx, lry, tile, uls, ult, dsdx, dtdy, flip, hudAlign);
            }

            void jfgTexRect(State *state, DisplayList **dl) { jfgTexRectCommon(state, dl, false); }
            void jfgTexRectFlip(State *state, DisplayList **dl) { jfgTexRectCommon(state, dl, true); }

            void jfgNoOp(State *state, DisplayList **dl) {
                const uint32_t tag = (*dl)->w0 & 0x00FFFFFFU;
                if (tag == 0x004A4647U /* 'JFG' */) {
                    tlState.fpBoneMask = (*dl)->w1;
                } else if (tag == 0x004A4648U /* 'JFH' */) {
                    const uint32_t w1 = (*dl)->w1;
                    tlState.pauseBorderActive = (w1 & 1U) != 0U;
                    if (tlState.pauseBorderActive) {
                        tlState.pauseBorderDefIdx = (w1 >> 8U) & 0xFFFFU;
                    } else if (tlState.pauseBorderDefIdx != 0U) {
                        tlState.pauseBorderLogged = true;
                    }
                } else if (tag == 0x004A4649U /* 'JFI' */) {
                    const bool active = ((*dl)->w1 & 1U) != 0U;
                    if (active != tlState.hudInstrumentsActive) {
                        state->flush();
                        tlState.hudInstrumentsActive = active;
                        if (active) {
                            state->rdp->setScissorAspect(G_EX_ASPECT_STRETCH);
                        } else {
                            state->rdp->setScissorAspect(G_EX_ASPECT_AUTO);
                            if (tlState.hudDiagCount > 0) {
                                tlState.hudDiagLogged = true;
                            }
                        }
                    }
                }
            }

            void jfgFullSync(State *state, DisplayList ** /*dl*/) {
                if (JfgModernCamera_ShouldDrawCrosshairDot()) {
                    state->flush();
                    RDP *rdp = state->rdp.get();
                    int32_t fbW = 320;
                    int32_t fbH = 240;
                    getFbDims(state, fbW, fbH);

                    /* Twine64-style crisp centered crosshair dot (resolution- & aspect-relative via N64 10.2 coords + G_EX_ORIGIN_CENTER). */
                    const int32_t cx = 0; /* G_EX_ORIGIN_CENTER adds colorImage.width*2 automatically */
                    const int32_t cy = fbH * 2;
                    const int32_t outer_r = 5; /* ~1.25 N64 px (~3.8px @720p, ~4.2px @800p, ~7.5px @1440p) */
                    const int32_t inner_r = 3; /* ~0.75 N64 px (~2.2px @720p, ~2.5px @800p, ~4.5px @1440p) */

                    /* G_CC_PRIMITIVE = (0, 0, 0, PRIMITIVE, 0, 0, 0, PRIMITIVE) */
                    constexpr uint32_t kCombL = (15U << 20) | (31U << 15) | (7U << 12) | (7U << 9) | (15U << 5) | 31U;
                    constexpr uint32_t kCombH = (15U << 28) | (15U << 24) | (7U << 21) | (7U << 18) | (3U << 15) | (7U << 12) | (3U << 9) | (3U << 6) | (7U << 3) | 3U;
                    constexpr uint64_t kCombPrim = (static_cast<uint64_t>(kCombH) << 32) | static_cast<uint64_t>(kCombL);

                    ExtendedAlignment centerAlign{};
                    centerAlign.leftOrigin = G_EX_ORIGIN_CENTER;
                    centerAlign.rightOrigin = G_EX_ORIGIN_CENTER;

                    rdp->pushScissor();
                    rdp->setScissor(0U, 0, 0, fbW * 4, fbH * 4);
                    rdp->setOtherMode(0x00000000U /* G_CYC_1CYCLE */, 0x00504240U /* G_RM_XLU_SURF */);
                    rdp->setCombine(kCombPrim);
                    rdp->setPrimColor(0U, 0U, 0x000000C8U /* black outline, alpha 200 */);
                    rdp->fillRect(cx - outer_r, cy - outer_r, cx + outer_r, cy + outer_r, centerAlign);
                    rdp->setPrimColor(0U, 0U, 0xFFFFFFF0U /* crisp white dot, alpha 240 */);
                    rdp->fillRect(cx - inner_r, cy - inner_r, cx + inner_r, cy + inner_r, centerAlign);
                    rdp->popScissor();
                }
                state->fullSync();
            }
        } // namespace

        void requestDiagFrame(void) {
            g_diag_frames_left.fetch_add(1);
        }

        void reset(State *state) {
            tlState.pendingOrthoWide = false;
            GBI_F3D::reset(state);
            tlDiagActive = false;
            if (g_diag_frames_left.load() > 0) {
                int expected = g_diag_frames_left.load();
                while (expected > 0 && !g_diag_frames_left.compare_exchange_weak(expected, expected - 1)) {}
                if (expected > 0) {
                    static std::atomic<int> s_diag_seq{0};
                    tlDiagIdx = s_diag_seq.fetch_add(1) + 1;
                    tlDiagActive = true;
                    std::fprintf(stderr, "[DIAG#%d] === Frame Start ===\n", tlDiagIdx);
                }
            }
            for (auto &m : tlState.matrices) {
                m = hlslpp::float4x4::identity();
            }
            for (auto &m : tlState.modelMatrices) {
                m = hlslpp::float4x4::identity();
            }
            tlState.isProjSlot.fill(false);
            tlState.hasModelMatrix.fill(false);
            tlState.mtxRdramAddrs.fill(0);
            tlState.activeSlot = 0;
            tlState.dmaOffsetMtx = 0;
            tlState.dmaOffsetVtx = 0;
            tlState.billboard = 0;
            tlState.vtx0Transformed = hlslpp::float4(0.0f, 0.0f, 0.0f, 1.0f);
            tlState.texOffsetTable.fill(0);
            tlState.texOffsetCount = 0;
            tlState.texOffsetIdx = 0;
            tlState.texOffsetEnabled = false;
            tlState.pendingOrthoWide = false;
            tlState.fpBoneMask = 0xFFFFFFFFU;
            tlState.slotBoneIdx.fill(-1);
            tlState.vtxBoneHidden.fill(0);
            tlState.pauseBorderActive = false;
            tlState.pauseBorderDefIdx = 0U;
            tlState.pauseBorderShiftX = 0.0f;
            tlState.pauseBorderOrigX.fill(0);
            tlState.hudInstrumentsActive = false;
        }

        void setup(GBI *gbi) {
            GBI_F3D::setup(gbi);

            gbi->map[0x00] = &jfgNoOp;
            gbi->map[F3D_G_MTX] = &jfgMatrix;
            gbi->map[0x02] = &jfgSetTexOffsetTable;
            gbi->map[F3D_G_VTX] = &jfgVertex;
            gbi->map[0x05] = &jfgDmaTri;
            gbi->map[0x07] = &jfgDmaDl;
            gbi->map[F3D_G_MOVEWORD] = &jfgMoveWord;
            gbi->map[F3D_G_TRI1] = &jfgDmaOffsets;
            gbi->map[G_SETTIMG] = &jfgSetTextureImage;
            gbi->map[G_SETSCISSOR] = &jfgSetScissor;
            gbi->map[G_FILLRECT] = &jfgFillRect;
            gbi->map[G_TEXRECT] = &jfgTexRect;
            gbi->map[G_TEXRECTFLIP] = &jfgTexRectFlip;
            gbi->map[G_RDPFULLSYNC & 0xFFU] = &jfgFullSync;

            gbi->resetFromTask = &reset;
            gbi->resetFromLoad = &reset;
        }
    }
}
