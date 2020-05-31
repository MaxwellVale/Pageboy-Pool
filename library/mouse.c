#include <math.h>
#include <stdbool.h>
#include "mouse.h"
#include "ball.h"
#include "cue.h"
#include "sdl_wrapper.c"

const double DISTANCE = 5;
const double VEL_SCALAR = 220;

void mouse_handle_firing(key_event_type_t type, body_t *cue, ball_t *cueball) {
    // if mouse moving, rotate cue appropriately
    if (type == SDL_MOUSEMOTION) {
        //Get mouse position
        double x, y;
        SDL_GetMouseState((int)&x, (int)&y);

        double opposite = body_get_centroid(ball_get_body(cueball)).y - y;
        double hypotenuse = sqrt((body_get_centroid(ball_get_body(cueball)).x - x) *
                                (body_get_centroid(ball_get_body(cueball)).x - x) +
                                (ball_get_body(cueball)).y - y) * (ball_get_body(cueball)).y - y));
        double angle = (asin(opposite / hypotenuse));

        if (x > body_get_centroid(ball_get_body(cueball)).x && y < body_get_centroid(ball_get_body(cueball)).y) {
            angle += 2*M_PI;
        }

        else if (x < body_get_centroid(ball_get_body(cueball)).x) {
            angle += M_PI;
        }

        body_set_rotation_about_point(cue, angle, body_get_centroid(cueball);
    }
    // if mouse pressed, move cue back
    else if (type == SDL_MOUSEBUTTONDOWN) {
        double angle = (body_get_angle(cue_get_body(cue));

        double dx = DISTANCE * (cos(angle));
        double dy = DISTANCE * (sin(angle));

        body_translate(cue, vector_t{dx, dy});
    }
    // if mouse released, move cue with velocity
    else if (type == SDL_MOUSEBUTTONUP) {
        double dx = -1 * VEL_SCALAR * (cos(angle));
        double dy = -1 * VEL_SCALAR * (sin(angle));

        body_set_velocity(cue, vector_t{dx,dy});
    }

}

void mouse_handle_placing (key_event_type_t type, body *cue, ball *cueball) {
    if (type == SDL_MOUSEMOTION) {
        //Get mouse position
        double x, y;
        SDL_GetMouseState((int)&x, (int)&y);
        body_set_centroid(ball_get_body(cueball), vector_t{x, y});
    }
    else if (type == SDL_MOUSEBUTTONDOWN) {
        return;
    }
}

bool mouse_handle_button(type, list_t *box) {
    if(type == SDL_MOUSEBUTTONDOWN) {
        //Get mouse position
        double x, y;
        SDL_GetMouseState((int)&x, (int)&y);
        //Check if mouse is in button
        bool inside = true;

        double left = ((vector_t*)list_get(box, 0))[0].x;
        double right = ((vector_t*)list_get(box, 1))[0].x;
        double top = ((vector_t*)list_get(box, 0))[0].y;
        double bottom = ((vector_t*)list_get(box, 2))[0].y;

        if (x < left || x > right|| y < bottom || y > top) {
           inside = false;
        }
        return inside;
    }
    return false;
}

void mouse_handle_menu (key_event_type_t type, list_t *box1, list_t *box2) {
    if (mouse_handle_button(type, box1)) {
        //go to game state singleplayer
    }
    if (mouse_handle_button(type, box2)) {
        //go to game state multiplayer
    }
}
