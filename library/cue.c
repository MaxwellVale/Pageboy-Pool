#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "cue.h"

const int CUE_WIDTH = 10;
const int CUE_HEIGHT = 300;
const int CUE_MASS = 171;
const int BOX_VERTICES = 4;

typedef struct cue {
    body_t *cue_body;
    double width;
    double height;
} cue_t;

cue_t *cue_init(vector_t centroid) {
    list_t *shape = cue_generate_points((vector_t){CUE_HEIGHT, CUE_WIDTH});
    rgb_color_t color = {0.0, 0.0, 0.0};
    char *info = "../assets/cue.png";
    body_t *body = body_init_with_info(shape, CUE_MASS, color, info, (free_func_t)free);
    body_set_centroid(body, centroid);
    cue_t *cue = malloc(sizeof(cue_t));
    assert(cue != NULL);
    cue->cue_body = body;
    cue->width = CUE_WIDTH;
    cue->height = CUE_HEIGHT;
    return cue;
}

list_t *cue_generate_points(vector_t dimensions) {
    double width = dimensions.x;
    double height = dimensions.y;
    list_t *points = list_init(BOX_VERTICES, (free_func_t)free);
    vector_t *v1 = malloc(sizeof(vector_t));
    assert (v1 != 0);
    v1[0] = (vector_t){0.5*width, 0.5*height};
    list_add(points, v1);

    vector_t *v2 = malloc(sizeof(vector_t));
    assert (v2 != 0);
    v2[0] = (vector_t){-0.5*width, 0.5*height};
    list_add(points, v2);

    vector_t *v3 = malloc(sizeof(vector_t));
    assert (v3 != 0);
    v3[0] = (vector_t){-0.5*width, -0.5*height};
    list_add(points, v3);

    vector_t *v4 = malloc(sizeof(vector_t));
    assert (v4 != 0);
    v4[0] = (vector_t){0.5*width, -0.5*height};
    list_add(points, v4);
    return points;
}

double cue_get_height(cue_t *cue) {
    return cue->height;
}

double cue_get_width(cue_t *cue) {
    return cue->width;
}

body_t * cue_get_body(cue_t *cue) {
    return cue->cue_body;
}

void cue_free(cue_t *cue) {
    body_free(cue->cue_body);
    free(cue);
}
