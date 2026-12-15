#ifndef _GSTORED_H_
#define _GSTORED_H_

typedef struct dc_groupinfo {
    struct v11group* group;
    br_renderer_state_stored* stored;
    br_renderer_state_stored* default_state;
} dc_groupinfo;

#ifdef BR_GEOMETRY_STORED_PRIVATE

#include "gstored_base.h"

/* Nothing is cached per model: vertices are transformed and sent to the
 * Tile Accelerator every frame straight from the v11model. */
typedef struct br_geometry_stored {
    BR_GEOMETRY_STORED_BASE;
    br_bounds3_f* group_bounds; /* one per group; NULL: not worth testing */
} br_geometry_stored;

#endif
#endif /* _GSTORED_H_ */
