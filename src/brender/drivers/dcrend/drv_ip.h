#ifndef _DRV_IP_H_
#define _DRV_IP_H_

#include "commonrend.h"

#ifndef NO_PROTOTYPES

/* device.c */
br_device* DeviceDCAllocate(const char* identifier, const char* arguments);

/* rendfcty.c */
br_renderer_facility* RendererFacilityDCInit(br_device* dev);

/* outfcty.c */
br_output_facility* OutputFacilityDCInit(br_device* dev, br_renderer_facility* rendfcty);

/* devpixmp.c */
br_device_pixelmap* DevicePixelmapDCAllocateFront(br_device* dev, br_output_facility* outfcty, br_token_value* tv);

/* renderer.c */
br_renderer* RendererDCAllocate(br_device* device, br_renderer_facility* facility, br_device_pixelmap* dest);

/* sstate.c */
br_renderer_state_stored* RendererStateStoredDCAllocate(br_renderer* renderer, state_stack* base_state, br_uint_32 m,
    br_token_value* tv);

/* state.c and friends */
void StateDCInit(state_all* state, void* res);
void StateDCInitMatrix(state_all* state);
void StateDCInitCull(state_all* state);
void StateDCInitClip(state_all* state);
void StateDCInitSurface(state_all* state);
void StateDCInitPrimitive(state_all* state);
void StateDCInitOutput(state_all* state);
void StateDCInitHidden(state_all* state);
void StateDCInitLight(state_all* state);
struct br_tv_template* StateDCGetStateTemplate(state_all* state, br_token part, br_int_32 index);
void StateDCReset(state_cache* cache);
br_boolean StateDCPush(state_all* state, uint32_t mask);
br_boolean StateDCPop(state_all* state, uint32_t mask);
void StateDCDefault(state_all* state, uint32_t mask);
void StateDCUpdateScene(state_cache* cache, state_stack* state);
void StateDCUpdateModel(state_cache* cache, state_matrix* matrix);
void StateDCFillModel(state_stack* state, uint32_t states, shader_data_model* model);
void StateDCFillModelTexture(state_stack* state, uint32_t states, shader_data_model* model,
    struct br_buffer_stored** colour_map, br_boolean* filter_linear, br_boolean* palette_dirty,
    const br_uint_32** palette_entries);
void StateDCCopy(state_stack* dst, state_stack* src, uint32_t mask);

/* gstored.c */
br_geometry_stored* GeometryStoredDCAllocate(struct br_geometry_v1_model* gv1model, const char* id, struct br_renderer* r, struct v11model* model);
br_error GeometryStoredDCRenderImmediate(struct br_geometry_v1_model* gv1model, struct br_renderer* r, struct v11model* model,
    struct br_renderer_state_stored* default_state);
void StoredDCRenderGroup(struct br_geometry_stored* self, struct br_renderer* renderer, struct dc_groupinfo* groupinfo);

/* gv1buckt.c */
br_geometry_v1_buckets* GeometryV1BucketsDCAllocate(br_renderer_facility* type, const char* id);

/* sbuffer_common.c */
struct br_buffer_stored* BufferStoredDCAllocate(struct br_renderer* renderer, br_token use, struct br_device_pixelmap* pm, br_token_value* tv);

/* onscreen.c */
br_token DCOnScreenCheck(br_renderer* self, const br_matrix4* model_to_screen, const br_bounds3_f* bounds);

/* devclut.c */
struct br_device_clut* DeviceClutDCAllocate(br_device* dev, char* identifier);

/* glrend/compat/compat.c */
br_geometry_lighting* GeometryLightingNullAllocate(br_renderer_facility* type, const char* id);
br_geometry_v1_model* GeometryV1ModelDCAllocate(br_renderer_facility* type, const char* id);

#endif
#endif /* _DRV_IP_H_ */
