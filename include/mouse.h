#ifndef __MOUSE_H__
#define __MOUSE_H__

#include <stdbool.h>
#include "vector.h"
#include "body.h"
#include "ball.h"
#include "sdl_wrapper.h"

void mouse_handle_firing(key_event_type_t type, body_t *cue, ball_t *cueball);

void mouse_handle_placing (key_event_type_t type, body_t *cue, ball_t *cueball);

void mouse_handle_menu (key_event_type_t type, list_t *box1, list_t *box2);

#endif // #ifndef __MOUSE_H__
