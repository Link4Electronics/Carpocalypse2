#ifndef _GV1BUCKT_H_
#define _GV1BUCKT_H_

#ifdef BR_GEOMETRY_V1_BUCKETS_PRIVATE

typedef struct br_geometry_v1_buckets {
    const struct br_geometry_v1_buckets_dispatch* dispatch;
    const char* identifier;
    struct br_device* device;
    struct br_renderer_facility* renderer_facility;
} br_geometry_v1_buckets;

#endif
#endif
