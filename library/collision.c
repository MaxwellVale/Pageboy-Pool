#include <float.h>
#include "collision.h"
#include <assert.h>

bool find_collision(list_t *shape1, list_t *shape2) {
    list_t *axes1 = get_axes(shape1);
    list_t *axes2 = get_axes(shape2);
    bool overlap = (check_overlap(shape1, shape2, axes1) && check_overlap(shape1, shape2, axes2));
    list_free(axes1);
    list_free(axes2);
    return overlap;
}

bool check_overlap(list_t *shape1, list_t *shape2, list_t *axes) {
    for (size_t i = 0; i < list_size(axes); i++) {
      vector_t axis = ((vector_t*)list_get(axes, i))[0];
      vector_t p1 = project_shape(shape1, axis, axes);
      vector_t p2 = project_shape(shape2, axis, axes);
      if (!((p1.x < p2.y && p1.x > p2.x) || (p2.x < p1.y && p2.x > p1.x))) {
        return false;
      }
    }
    return true;
}

vector_t project_shape(list_t *shape, vector_t axis_before_normalized, list_t *axes) {
    vector_t axis = vec_normalize(axis_before_normalized);
    double min = vec_dot(axis, ((vector_t*)list_get(shape, 0))[0]);
    double max = min;
    for (size_t i = 1; i < list_size(shape); i++) {
      double p = vec_dot(axis, ((vector_t*)list_get(shape, i))[0]);
      if (p < min) {
        min = p;
      }
      else if (p > max) {
        max = p;
      }
    }
    vector_t proj = {min, max};
    return proj;
}

list_t *get_axes(list_t *shape) {
    list_t *axes = list_init(list_size(shape), (free_func_t)free);
    for (size_t i = 0; i < list_size(shape); i++) {
      vector_t p1 = ((vector_t *)list_get(shape, i))[0];
      vector_t p2 = ((vector_t *)list_get(shape, i + 1 == list_size(shape) ? 0 : i + 1))[0];
      vector_t edge = vec_subtract(p2, p1);
      vector_t normal = vec_get_normal(edge);
      vector_t *norm = malloc(sizeof(vector_t));
      assert(norm != NULL);
      norm[0] = normal;
      list_add(axes, norm);
    }
    return axes;
}
