#include <math.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "mouse.h"
#include "ball.h"

const double DISTANCE = 100;
const double VEL_SCALAR = 100;

void mouse_handle_firing(int type, body_t *cue, ball_t *cueball, scene_t *scene) {
    // if mouse moving, rotate cue appropriately
    // if (type == SDL_MOUSEMOTION) {
    //     //Get mouse position
    //     int x, y;
    //     SDL_GetMouseState(&x, &y);
    //
    //     double opposite = body_get_centroid(ball_get_body(cueball)).y - (double)y;
    //     double hypotenuse = sqrt((body_get_centroid(ball_get_body(cueball)).x - (double)x) *
    //                             (body_get_centroid(ball_get_body(cueball)).x - (double)x) +
    //                             (body_get_centroid(ball_get_body(cueball)).y - (double)y) *
    //                             (body_get_centroid(ball_get_body(cueball)).y - (double)y));
    //     double angle = (asin(opposite / hypotenuse));
    //
    //     if (x > body_get_centroid(ball_get_body(cueball)).x && y < body_get_centroid(ball_get_body(cueball)).y) {
    //         angle += 2*M_PI;
    //     }
    //
    //     else if (x < body_get_centroid(ball_get_body(cueball)).x) {
    //         angle += M_PI;
    //     }
    //
    //     body_set_rotation_about_point(cue, angle, body_get_centroid(ball_get_body(cueball)));
    // }
    // if mouse pressed, move cue back
    if (type == SDL_MOUSEBUTTONDOWN) {
        double angle = body_get_angle(cue);

        double dx = DISTANCE * (cos(angle));
        double dy = DISTANCE * (sin(angle));

        body_translate(cue, (vector_t){dx, dy});
    }
    // if mouse released, move cue with velocity
    else if (type == SDL_MOUSEBUTTONUP) {
        double angle = body_get_angle(cue);
        double dx = -1 * VEL_SCALAR * (cos(angle));
        double dy = -1 * VEL_SCALAR * (sin(angle));

        body_set_velocity(cue, (vector_t){dx,dy});
        scene_set_state(scene, 3);
    }

}

void mouse_handle_placing (int type, ball_t *cueball, scene_t *scene) {
    if (type == SDL_MOUSEMOTION) {
        //Get mouse position
        int x, y;
        SDL_GetMouseState(&x, &y);
        body_set_centroid(ball_get_body(cueball), (vector_t){(double)x, (double)y});
    }
    else if (type == SDL_MOUSEBUTTONDOWN) {
        printf("set state\n");
        scene_set_state(scene, 2);
    }
}

bool mouse_handle_button(int type, list_t *box) {
    if(type == SDL_MOUSEBUTTONDOWN) {
        //Get mouse position
        int x, y;
        SDL_GetMouseState(&x, &y);
        //Check if mouse is in button
        bool inside = true;

        double left = ((vector_t*)list_get(box, 0))[0].x;
        double right = ((vector_t*)list_get(box, 1))[0].x;
        double top = ((vector_t*)list_get(box, 0))[0].y;
        double bottom = ((vector_t*)list_get(box, 2))[0].y;

        if ((double)x < left || (double)x > right|| (double)y < bottom || (double)y > top) {
           inside = false;
        }
        return inside;
    }
    return false;
}

void mouse_handle_menu (int type, list_t *box1, list_t *box2) {
    if (mouse_handle_button(type, box1)) {
        //go to game type singleplayer
    }
    if (mouse_handle_button(type, box2)) {
        //go to game type multiplayer
    }
}
