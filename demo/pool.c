#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "forces.h"
#include "scene.h"
#include "sdl_wrapper.h"
#include "collision.h"
#include "mouse.h"
#include "cue.h"

const int MIN_Y = 0;
const int MIN_X = 0;
const int MAX_Y = 1000;
const int MAX_X = 2*MAX_Y;
const int OBJ_SPACING = 10;
const int NUM_COLS = 10;
const int NUM_ROWS = 3;
const int BOX_WIDTH = (MAX_Y - OBJ_SPACING*(NUM_COLS+1)) / NUM_COLS;
const int BOX_HEIGHT = BOX_WIDTH / 3;
const int BALL_RADIUS = BOX_HEIGHT / 2;
const int BALL_VERTICES = 1000;
const int CUE_WIDTH = 300;
const int CUE_HEIGHT = 10;
const int CUE_MASS = 171;
const int BOX_VERTICES = 4;
const double BOX_MASS = INFINITY;
const int BALL_INDEX = 9;
const int NUM_BALLS = 16;
const double WALL_ELASTICITY = 0.8;
const double BALL_ELASTICITY = 0.92;
const double FRICTION_CONST = 9.8*0.25;
const vector_t LEFT_WALL[] = {{297, 388}, {301, 388}, {309, 379}, {309, 125}, {299, 115}, {297, 115}};
const vector_t RIGHT_WALL[] = {{948, 387}, {943, 387}, {935, 376}, {935, 127}, {944, 116}, {948, 116}};
const vector_t TOP_LEFT_WALL[] = {{322, 414}, {322, 410}, {332, 402}, {601, 402}, {605, 410}, {605, 414}};
const vector_t TOP_RIGHT_WALL[] = {{639, 414}, {639, 410}, {643, 402}, {914, 402}, {922, 409}, {922, 413}};
const vector_t BOTTOM_LEFT_WALL[] = {{321, 93}, {330, 101}, {599, 101}, {604, 92}, {604, 89}, {321, 89}};
const vector_t BOTTOM_RIGHT_WALL[] = {{639, 92}, {646, 101}, {913, 101}, {923, 93}, {923, 90}, {639, 90}};
const vector_t TOP_LEFT_POCKET[] = {{298, 393}, {317, 412}, {297, 394}};
const vector_t TOP_RIGHT_POCKET[] = {{926, 411}, {945, 381}, {941, 408}};
const vector_t BOTTOM_LEFT_POCKET[] = {{315, 89}, {295, 109}, {295, 112}};
const vector_t BOTTOM_RIGHT_POCKET[] = {{930, 89}, {950, 109}, {944, 95}};
const vector_t TOP_POCKET[] = {{606, 416}, {637, 416}, {622, 424}};
const vector_t BOTTOM_POCKET[] = {{622, 80}, {609, 82}, {623, 72}, {635, 82}};
const vector_t KITCHEN[] = {{462, 100}, {462, 400}, {328, 400}, {328, 100}};
const vector_t FIRST_BALL_COORDS = {778, 250};
const vector_t MENU_BUTTON_1[] = {{267, 230}, {613, 230}, {613, 172}, {267, 172}};
const vector_t MENU_BUTTON_2[] = {{629, 230}, {975, 230}, {975, 172}, {629, 172}};
const vector_t PLAYER_1_INFO_BUBBLE[] = {{29, 420}, {44, 434}, {227, 434}, {242, 420}, {242, 286}, {227, 271}, {44, 271}, {29, 286}};
const vector_t PLAYER_2_INFO_BUBBLE[] = {{29, 212}, {44, 227}, {227, 227}, {242, 212}, {242, 79}, {227, 64}, {44, 64}, {29, 79}};
const vector_t PLAYER_1_BALL_RACK = {50, 325};
const vector_t PLAYER_2_BALL_RACK = {50, 118};
const int BALL_RACK_SPACING = 3;
enum gamestate {
    MENU = 0,
    PLACING = 1,
    FIRING = 2,
    SETTLING = 3,
    GAME_OVER = 4
};

void scene_add_wall(scene_t *scene, vector_t coords[]) {
    int elements = (sizeof(coords) / sizeof(coords[0]));
    list_t *points = list_init(elements, (free_func_t) free);
    for (size_t i = 0; i < elements; i++) {
        vector_t *vec = malloc(sizeof(vector_t));
        vector_t[0] = coords[i];
        list_add(points, vec);
    }
    body_t *wall = body_init(points, DBL_MAX, rgb_color_t {0,0,0});
    scene_add_body(scene, wall);
}

void scene_add_ball_collisions(scene_t *scene, list_t *balls) {
    for (int i = 0; i < list_size(balls); i++) {
        body_t *curr_body = ball_get_body(list_get(balls, i));
        create_ideal_friction(scene, FRICTION_CONST, body);
        for (int j = 0; j < 4; j++) {
            body_t *wall = scene_get_body(scene, j);
            create_physics_collision(scene, WALL_ELASTICITY, curr_body, wall);
        }
        for (int l = 4; j < BALL_INDEX; j++) {
            // either use physics collision with removal or make a new physics collision to translate the pocketed ball
            body_t *pocket = scene_get_body(scene, l);
            if (i == 0) {
                create_physics_collision_with_translation(scene, WALL_ELASTICITY, curr_body, pocket, curr_body, BALL_RACK_SPACING);
            }
            else {
                create_physics_collision_with_translation(scene, WALL_ELASTICITY, curr_body, pocket, curr_body, BALL_RACK_SPACING);
            }
        }
        for (int k = i; k < NUM_BALLS; k++) {
            body_t *temp_body = ball_get_body(list_get(balls, k));
            create_physics_collision(scene, BALL_ELASTICITY, curr_body, temp_body));
        }
    }
}

list_t *scene_add_balls(scene_t *scene, vector_t cue_start, vector_t ball_start) {
    list_t *balls = scene_get_balls(scene);
    list_add(balls, ball_init(0, cue_start));
    double radius = ball_get_radius(list_get(balls, 0));
    vector_t curr = ball_start;
    list_add(balls, ball_init(1, ball_start));
    double x_inc = cos(M_PI/6)*radius;
    double y_inc = sin(M_PI/6)*radius;
    curr = vec_add(curr, (vector_t){x_inc, y_inc});
    vector_t loc = curr;
    for (size_t i = 2; i < 4; i++) {
        loc = vec_subtract(curr, vec_multiply((i-2), (vector_t){0,2*radius}));
        list_add(balls, ball_init(i, loc));
    }
    curr = vec_add(curr, (vector_t){x_inc, y_inc});
    for (size_t j = 4; j < 7; j++) {
        loc = vec_subtract(curr, vec_multiply((j-2), (vector_t){0,2*radius}));
        list_add(balls, ball_init(j, loc));
    }
    curr = vec_add(curr, (vector_t){x_inc, y_inc});
    for (size_t k = 7; k < 11; k++) {
        loc = vec_subtract(curr, vec_multiply((k-2), (vector_t){0,2*radius}));
        list_add(balls, ball_init(j, loc));
    }
    curr = vec_add(curr, (vector_t){x_inc, y_inc});
    for (size_t l = 11; l < NUM_BALLS; l++) {
        loc = vec_subtract(curr, vec_multiply((l-2), (vector_t){0,2*radius}));
        list_add(balls, ball_init(j, loc));
    }
    size_t cent_ball_num = 5;
    vector_t cent_loc = body_get_centroid(ball_get_body(list_get(balls, cent_ball_num)));

    float rand_swaps = ((((float)rand() / RAND_MAX) * (NUM_BALLS + 1)));
    for (size_t m = 0; m < rand_swaps; m++) {
        size_t rand1 = (size_t)((((float)rand() / RAND_MAX) * (NUM_BALLS))+1);
        size_t rand2 = (size_t)((((float)rand() / RAND_MAX) * (NUM_BALLS))+1);
        while (rand2 == rand1) {
            rand2 = (size_t)((((float)rand() / RAND_MAX) * (NUM_BALLS))+1);
        }
        body_t *r1_body = ball_get_body(list_get(balls, rand1));
        body_t *r2_body = ball_get_body(list_get(balls, rand2));
        vector_t r1_cent = body_get_centroid(r1_body);
        vector_t r2_cent = body_get_centroid(r2_body);
        body_set_centroid(r1_body, r2_cent);
        if (r2_cent == cent_loc) {
            cent_ball_num = ball_get_num(list_get(balls, rand1));
        }
        body_set_centroid(r2_body, r1_cent);
        if (r1_cent == cent_loc) {
            cent_ball_num = ball_get_num(list_get(balls, rand2));
        }
    }

    body_t *cent_body = ball_get_body(list_get(balls, cent_ball_num));
    body_t *eight_ball = ball_get_body(list_get(balls, 8));
    vector_t eight_ball_cent = body_get_centroid(eight_ball);
    body_set_centroid(eight_ball, cent_loc);
    body_set_centroid(cent_body, eight_ball_cent);

    scene_add_ball_collisions(scene, balls);
    return balls;
}

void scene_add_pockets(scene_t *scene) {
    //adds bodies that the balls can collide with in the pockets
    scene_add_wall(scene, TOP_LEFT_POCKET);
    scene_add_wall(scene, TOP_POCKET);
    scene_add_wall(scene, TOP_RIGHT_POCKET);
    scene_add_wall(scene, BOTTOM_RIGHT_POCKET);
    scene_add_wall(scene, BOTTOM_POCKET);
    scene_add_wall(scene, BOTTOM_LEFT_POCKET);
}

void scene_add_cue(scene_t *scene, rgb_color_t col) {
    vector_t coords = vec_subtract(body_get_centroid(cue_ball), vector_t{BALL_RADIUS*2 + .5*CUE_HEIGHT, 0});
    cue_t *cue = cue_init(coord);
    scene_add_body(scene, cue_get_body(cue));


    size_t cue_index = scene_bodies(scene)-1;
    body_t *cue = scene_get_body(scene, cue_index);
    list_t *for_aux = list_init(1, NULL);
    list_add(for_aux, cue);
    create_physics_collision_with_removal(scene, 1.0, ball, box, for_aux, 0.0);
}

list_t *populate_scene(scene_t *scene) {
    //add walls
    scene_add_wall(scene, TOP_LEFT_WALL);
    scene_add_wall(scene, TOP_RIGHT_WALL);
    scene_add_wall(scene, BOTTOM_LEFT_WALL);
    scene_add_wall(scene, BOTTOM_RIGHT_WALL);
    scene_add_wall(scene, LEFT_WALL);
    scene_add_wall(scene, RIGHT_WALL);

    //ADD 6 boxes for the pockets, rotate the corner boxes
    scene_add_pockets(scene);
    //add player
    player1 = player_init("solid");
    player2 = player_init("stripe");
    scene_add_player(scene, player1);
    scene_add_player(scene, player2);
    //list_t *points = generate_box_points((vector_t){BOX_WIDTH, BOX_HEIGHT});
    //add ball
    vector_t cue_ball_start_coords = {0,0};
    vector_t ball_start_coords = {0,0};
    list_t *balls = scene_add_balls(scene, cue_ball_start_coords, FIRST_BALL_COORDS);

    scene_add_ball_list(scene, balls);


    //scene_add_cue(scene);
    //add cue

}



bool balls_moving(list_t *balls) {
    for (int i = 0; i < NUM_BALLS; i++) {
        body_t *ball = ball_get_body(list_get(balls, i));
        if (body_get_velocity(ball) != VEC_ZERO) {
            return 0;
        }
    }
    return 1;
}

void update_game_state(scene_t scene, cue_t *cue, key_event_type_t type) {
    list_t *balls = scene_get_balls(scene);
    int game_state = ((int*)(state))[0];
    // menu
    if (scene_get_state(scene) == 0) {

        scene_set_state(scene, 2);
    }
    // firing
    else if (scene_get_state(scene) == 2) {
        // add cue again to scene
        // maybe check if the last ball in the list is the cue?
        bool moving = balls_moving(balls);
        if (!moving && (scene_get_bodies(scene, scene_bodies(scene)-1) == list_get(balls, NUM_BALLS-1))) {
            scene_add_cue(scene, CUE_COLOR);
        }
        if (moving) {
            scene_set_state(scene, 3);
        }
    }
    // settling
    else if (scene_get_state(scene) == 3) {
        if (!balls_moving(balls)) {
            player_t *curr_player = scene_get_current_player(scene);
            list_t *num_sunk = player_get_balls_sunk(curr_player);
            // if foul (hit no balls or hit cue ball)
            if (player_get_turn_state(curr_player) == 1) {
                // Player loses turn and opponent is able to place cue
                player_set_turn_state(curr_player, 0);
                player_set_turn_state(player, 0);
                scene_switch_turn(scene);
                scene_set_state(scene, 1);
            }
            // if ball not sunk or sunk other player's ball
            else if (player_get_turn_state(curr_player) == 0) {
                scene_switch_turn(scene);
                scene_set_state(scene, 2);
            }
            //eight ball sunk
            else if (player_get_turn_state(curr_player) == 3) {
                if (list_size(num_sunk) == 8) {
                    //player wins
                }
                else {
                    //player loses
                }
                scene_set_state(scene, 4);
            }
        }
    }
    // game over
    else if (scene_get_state(scene) == 4) {
        scene_set_state(scene, 0);
    }
}

void on_key(char key, key_event_type_t type, double held_time, void *scene) {
    int game_state = scene_get_state((scene_t *)scene);
    if (game_state == 0) {
        mouse_handle_menu(type, list_t *box1, list_t *box2);
    }
    else if (game_state == 1) {
        mouse_handle_placing(type, scene_get_body(scene, scene_bodies(scene)-1), scene_get_body(scene, 13));
        scene_set_state((scene_t *)scene, 2);
    }
    else if (game_state == 4) {
        mouse_handle_firing(type, cue, cueball);
    }
}

int main() {
    srand(time(0));
    // initialize sdl demo
    sdl_init((vector_t){MIN_X, MIN_Y}, (vector_t){MAX_X, MAX_Y});
    sdl_on_key((key_handler_t)on_key);
    // initialize scene and components
    scene_t *scene = scene_init();
    assert(scene != NULL);
    // For now, the game will start at PLACING state (1)
    // Will update to start at MENU state (0)
    scene_set_state(scene, 1);
    populate_scene(scene);
    while (!sdl_is_done(scene) && !update_pos(scene)) {
        //update scene
        scene_tick(scene, time_since_last_tick());
        update_game_state (scene);
        sdl_render_scene(scene);
    }
    sdl_free_images();
    scene_free(scene);
    return 0;
}
