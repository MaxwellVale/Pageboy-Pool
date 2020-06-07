#ifndef __MOUSE_H__
#define __MOUSE_H__

#include <stdbool.h>
#include "vector.h"
#include "body.h"
#include "ball.h"
#include "sdl_wrapper.h"

void mouse_handle_firing(int type, body_t *cue, ball_t *cueball, scene_t *scene, double held_time);

void mouse_handle_placing (int type, ball_t *cueball, scene_t *scene);

void mouse_handle_menu (int type, list_t *box1, list_t *box2);

#endif // #ifndef __MOUSE_H__
