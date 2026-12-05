/* Bucket geometry format. The core requires one for Zs/Zbs scenes; the game
 * never diverts primitives into buckets on the hardware path, so rendering a
 * bucket list has nothing to draw. */
#include "drv.h"

#include "brassert.h"

static const struct br_geometry_v1_buckets_dispatch geometryV1BucketsDispatch;

#define F(f) offsetof(struct br_geometry_v1_buckets, f)
static struct br_tv_template_entry geometryV1BucketsTemplateEntries[] = {
    { BRT(IDENTIFIER_CSTR), F(identifier), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER },
    { BRT(RENDERER_FACILITY_O), F(renderer_facility), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER },
    { BRT(FACILITY_O), F(renderer_facility), BRTV_QUERY, BRTV_CONV_POINTER },
};
#undef F

br_geometry_v1_buckets* GeometryV1BucketsDCAllocate(br_renderer_facility* type, const char* id) {
    br_geometry_v1_buckets* self;

    self = BrResAllocate(type, sizeof(*self), BR_MEMORY_OBJECT);
    self->dispatch = &geometryV1BucketsDispatch;
    self->identifier = id;
    self->device = type->device;
    self->renderer_facility = type;
    ObjectContainerAddFront(type, (br_object*)self);
    return self;
}

static void BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, free)(br_object* _self) {
    br_geometry_v1_buckets* self = (br_geometry_v1_buckets*)_self;

    ObjectContainerRemove(self->renderer_facility, (br_object*)self);
    BrResFreeNoCallback(self);
}

static const char* BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, identifier)(br_object* self) {
    return ((br_geometry_v1_buckets*)self)->identifier;
}

static br_token BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, type)(br_object* self) {
    (void)self;
    return BRT_GEOMETRY_V1_BUCKETS;
}

static br_boolean BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, isType)(br_object* self, br_token t) {
    (void)self;
    return (t == BRT_GEOMETRY_V1_BUCKETS) || (t == BRT_GEOMETRY) || (t == BRT_OBJECT);
}

static br_device* BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, device)(br_object* self) {
    return ((br_geometry_v1_buckets*)self)->device;
}

static br_size_t BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, space)(br_object* self) {
    (void)self;
    return sizeof(br_geometry_v1_buckets);
}

static struct br_tv_template* BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, templateQuery)(br_object* _self) {
    br_geometry_v1_buckets* self = (br_geometry_v1_buckets*)_self;

    if (self->device->templates.geometryV1BucketsTemplate == NULL) {
        self->device->templates.geometryV1BucketsTemplate = BrTVTemplateAllocate(self->device,
            (br_tv_template_entry*)geometryV1BucketsTemplateEntries, BR_ASIZE(geometryV1BucketsTemplateEntries));
    }
    return self->device->templates.geometryV1BucketsTemplate;
}

static br_error BR_CMETHOD_DECL(br_geometry_v1_buckets_dc, render)(br_geometry_v1_buckets* self, br_renderer* renderer,
    br_primitive** buckets, br_int_32 nbuckets) {
    (void)self;
    (void)renderer;
    (void)buckets;
    (void)nbuckets;
    return BRE_OK;
}

static const struct br_geometry_v1_buckets_dispatch geometryV1BucketsDispatch = {
    ._reserved0 = NULL,
    ._reserved1 = NULL,
    ._reserved2 = NULL,
    ._reserved3 = NULL,
    ._free = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, free),
    ._identifier = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, identifier),
    ._type = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, type),
    ._isType = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, isType),
    ._device = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, device),
    ._space = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, space),

    ._templateQuery = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, templateQuery),
    ._query = BR_CMETHOD_REF(br_object, query),
    ._queryBuffer = BR_CMETHOD_REF(br_object, queryBuffer),
    ._queryMany = BR_CMETHOD_REF(br_object, queryMany),
    ._queryManySize = BR_CMETHOD_REF(br_object, queryManySize),
    ._queryAll = BR_CMETHOD_REF(br_object, queryAll),
    ._queryAllSize = BR_CMETHOD_REF(br_object, queryAllSize),

    ._render = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, render),
    ._renderOnScreen = BR_CMETHOD_REF(br_geometry_v1_buckets_dc, render),
};
