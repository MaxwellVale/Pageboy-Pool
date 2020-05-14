#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "body.h"
#include "collision.h"
#include "forces.h"
#include "scene.h"

// to be used as auxiliary state
typedef struct force_bodies {
    double force_const;
    list_t *bodies;
} force_bodies_t;

const double MIN_DIST = 5;

double get_length(vector_t v);

void gravity(void *aux) {
    force_bodies_t *fb = aux;
    double G = fb->force_const;
    body_t *body1 = list_get(fb->bodies, 0);
    body_t *body2 = list_get(fb->bodies, 1);
    // compute distance between bodies
    vector_t b1_centroid = body_get_centroid(body1);
    vector_t b2_centroid = body_get_centroid(body2);
    vector_t r12 = vec_subtract(b1_centroid, b2_centroid);
    double dist = get_length(r12);
    // avoids small number division
    if (dist > MIN_DIST) {
        // perform newtonian gravity calculations and apply to each body
        double scaling_factor =
            -1.0 * G * body_get_mass(body1) * body_get_mass(body2) / dist / dist / dist;
        vector_t force = vec_multiply(scaling_factor, r12);
        body_add_force(body1, force);
        body_add_force(body2, vec_negate(force));
    }
}

void create_newtonian_gravity(scene_t *scene, double G, body_t *body1, body_t *body2) {
    // creates auxiliary state struct and passes to scene force creator
    force_bodies_t *aux = malloc(sizeof(force_bodies_t));
    assert(aux != NULL);
    aux->force_const = G;
    list_t *bodies = list_init(2, NULL);
    list_add(bodies, body1);
    list_add(bodies, body2);
    aux->bodies = bodies;

    scene_add_bodies_force_creator(scene, (force_creator_t)gravity, aux, bodies, (free_func_t)free);
}

void spring(void *aux) {
    force_bodies_t *fb = aux;
    double k = fb->force_const;
    body_t *b1 = list_get(fb->bodies, 0);
    body_t *b2 = list_get(fb->bodies, 1);
    // compute distance between bodies
    vector_t b1_centroid = body_get_centroid(b1);
    vector_t b2_centroid = body_get_centroid(b2);
    vector_t r12 = vec_subtract(b1_centroid, b2_centroid);
    // perform hooke's law calculations and apply to each body
    vector_t force = vec_multiply(k, r12);
    body_add_force(b1, vec_negate(force));
    body_add_force(b2, force);
}

void create_spring(scene_t *scene, double k, body_t *body1, body_t *body2) {
    // creates auxiliary state struct and passes to scene force creator
    force_bodies_t *fb = malloc(sizeof(force_bodies_t));
    assert(fb != NULL);
    fb->force_const = k;
    list_t *bodies = list_init(2, NULL);
    list_add(bodies, body1);
    list_add(bodies, body2);
    fb->bodies = bodies;
    scene_add_bodies_force_creator(scene, (force_creator_t)spring, fb, bodies, (free_func_t)free);
}

void drag(void *aux) {
    force_bodies_t *fb = aux;
    double gamma = fb->force_const;
    body_t *body = list_get(fb->bodies, 0);
    // applies basic drag by scaling velocity by gamma and applies to body
    vector_t force = vec_multiply(gamma, body_get_velocity(body));
    body_add_force(body, vec_negate(force));
}

void create_drag(scene_t *scene, double gamma, body_t *body) {
    // creates auxiliary state struct and passes to scene force creator
    force_bodies_t *fb = malloc(sizeof(force_bodies_t));
    assert(fb != NULL);
    fb->force_const = gamma;
    list_t *bodies = list_init(1, NULL);
    list_add(bodies, body);
    fb->bodies = bodies;
    scene_add_bodies_force_creator(scene, (force_creator_t)drag, fb, bodies, (free_func_t)free);
}

double get_length(vector_t v) {
    double len = (v.x) * (v.x) + (v.y) * (v.y);
    return (sqrt(len));
}


void destructive_collision(void *aux) {
    force_bodies_t *fb = aux;
    body_t *b1 = list_get(fb->bodies, 0);
    body_t *b2 = list_get(fb->bodies, 1);
    list_t *s1 = body_get_shape(b1);
    list_t *s2 = body_get_shape(b2);
    //if the two bodies collide, mark them for removal
    if (find_collision(s1, s2)) {
        body_remove(b1);
        body_remove(b2);
    }
    list_free(s1);
    list_free(s2);
}

void create_destructive_collision(scene_t *scene, body_t *body1, body_t *body2) {
    // creates auxiliary state struct and passes to scene force creator
    force_bodies_t *fb = malloc(sizeof(force_bodies_t));
    assert(fb != NULL);
    fb->force_const = 0.0;
    list_t *bodies = list_init(2, NULL);
    list_add(bodies, body1);
    list_add(bodies, body2);
    fb->bodies = bodies;
    scene_add_bodies_force_creator(scene, (force_creator_t)destructive_collision, fb, bodies, (free_func_t)free);
}
