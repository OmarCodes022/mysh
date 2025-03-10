/*
** EPITECH PROJECT, 2024
** my_radar.h
** File description:
** a header file for my radar
*/

#ifndef MY_RADAR_H_
    #define MY_RADAR_H_
    #define M_PI 3.14159265358979323846
    #include <sys/types.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <myint.h>
    #include <mystd.h>
    #include <stdio.h>
    #include <math.h>
    #include <mystring.h>
    #include <myio.h>
    #include <myint.h>
    #include <myfloat.h>
    #include <unistd.h>
    #include <mysfml.h>
    #define CHUNK_ROWS 2
    #define CHUNK_COLS 2

typedef struct {
    float total_time;
    sfClock *stopwatch_clock;
    sfTime pause_time;
    int was_paused;
} stopwatch_t;

typedef struct {
    int a_count;
    int t_count;
    int remaining_airrafts;
    int show_hitboxes;
    int show_sprites;
    float speed_multiplier;
} entities_counts_t;

typedef struct {
    float d_x;
    float d_y;
    float a_x;
    float a_y;
    float speed;
    float delay;
    sfSprite *sprite;
    sfTexture *texture;
    sfRectangleShape *hitbox;
    float direction_x;
    float direction_y;
    float distance;
    float distance_use;
    int arrived;
    float x_origin_offset;
    float y_origin_offset;
    int corner_id;
    int index_in_aircrafts;
    int first_time;
} aircraft_t;

typedef struct {
    sfIntRect area;
    unsigned int planes_count;
    aircraft_t **aircrafts;
} corner_t;

typedef struct {
    float t_x;
    float t_y;
    float t_darius;
    sfSprite *sprite;
    sfTexture *texture;
    sfCircleShape *control_area;
} tower_t;

typedef struct {
    char *line;
    size_t len;
    int read;
    int a_count;
    int t_count;
    int a_capacity;
    int t_capacity;
    char *script_str;
} parsing_variables_t;

typedef struct {
    aircraft_t **aircrafts;
    tower_t **towers;
    parsing_variables_t *v;
    FILE *file;
} parse_context_t;

typedef struct {
    sfText *fps_text;
    sfText *stopwatch_text;
    sfText *remaining_text;
    sfText *pause_text;
    sfFont *font;
} text_resources_t;

typedef struct {
    sfRenderWindow *window;
    sfClock *clock;
    sfSprite *bg_sprite;
    sfTexture *bg_texture;
    text_resources_t texts;
    aircraft_t *aircrafts;
    tower_t *towers;
    entities_counts_t counts;
    int paused;
    corner_t *corners;
} radar_game_t;

void clean(aircraft_t *aircrafts, tower_t *towers,
    parsing_variables_t v, FILE *file);
int parse_script(aircraft_t **aircrafts, tower_t **towers,
    parsing_variables_t *v);
static void initialize_aircraft_sprites(aircraft_t *aircrafts, int count);
static void initialize_tower_sprites(tower_t *towers, int count);
void my_radar(aircraft_t *aircrafts, tower_t *towers,
    int a_count, int t_count);
float handle_clock(sfClock *clock);
static sfClock *initialize_clock(void);
static void cleanup_game(radar_game_t *game);
int is_within_boundries(float value, float start_limit, float end_limit);
radar_game_t initialize_game(aircraft_t *aircrafts, tower_t *towers,
    int a_count, int t_count);
void draw_entities(radar_game_t *game);
void draw_game_info(sfRenderWindow *window, radar_game_t *game);
void handle_aircraft_collisions(corner_t *corner, radar_game_t *game);
void swap_and_pop(aircraft_t **aircrafts, int *a_count, int index);
void assign_entity_to_chunk(aircraft_t *aircraft, corner_t *corners);
corner_t *initialize_corners(int screen_width, int screen_height, int a_count);
void cleanup_corners(corner_t *corners);
void assign_aircraft_to_chunk(aircraft_t *aircraft, corner_t *corners,
    int id_big_loop);

#endif /* !MY_RADAR_H_ */
