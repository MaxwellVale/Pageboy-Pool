#ifndef __CUE_H__
#define __CUE_H__

#include <stdbool.h>
#include "color.h"
#include "list.h"
#include "vector.h"
#include "body.h"

typedef struct cue cue_t;

body_t *cue_init(vector_t centroid);

list_t *cue_generate_points(vector_t dimensions);


double cue_get_height(cue_t *cue);

double cue_get_width(cue_t *cue);

body_t * cue_get_body(cue_t *cue);

void cue_free(cue_t *cue);

#endif // #ifndef __BODY_H__
