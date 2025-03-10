/*
** EPITECH PROJECT, 2024
** cfml.h
** File description:
** An h file for cfml functions
*/

#ifndef LIB_MY_SFML_H
    #define LIB_MY_SFML_H
    #include <SFML/Graphics/RenderWindow.h>
    #include <SFML/System/Clock.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>
    #include <stdlib.h>
    #include <time.h>
    #include <SFML/Audio.h>

typedef struct {
    int width;
    int height;
    int hard_mode;
} main_values_t;

typedef struct {
    sfTexture *background_texture;
    sfSprite *background_sprite;
    sfFont *font;
    sfText *text;
    sfText *score;
    sfText *old_score_text;
    char *old_score_str;
    char *final_time_str;
    char *temp;
    char *temp_old;
    char *tempp;
    char *tempp_old;
    sfText *to_restart;
} end_screen_values_t;

typedef struct {
    sfTexture *background_texture;
    sfSprite *background_sprite;
    sfFont *font;
    sfText *text_start;
    int next_window;
    int hard_mode;
    sfTexture *marvin_standing;
    sfSprite *marvin_standing_sprite;
    sfText *welcome;
} start_screen_values_t;

typedef struct {
    sfTexture *texture_background;
    sfTexture *texture_marvin;
    sfSprite *sprite_background;
    sfTexture *death_texture;
    sfVector2f scale;
    int marvins_num;
    sfClock *clock_move;
    sfText *text;
    sfFont *font;
    char *score_str;
    sfFont *font_target;
    sfText *target_text;
    float delta_time;
    float marvin_timer;
    float explosion_timer;
    sfClock *stopwatch_clock;
    sfTime elapsed_time;
    float seconds;
    sfText *stopwatch_text;
    sfFont *font_stopwatch;
    char *time_string;
    int final_time;
    sfIntRect death_rect;
    sfIntRect rect;
    char *temp2;
} play_game_t;

typedef struct {
    sfSprite *sprite;
    sfVector2f position;
    sfVector2f direction;
    float remaining_distance;
    float total_distance;
    int killed;
    int marvins_num;
    int counted;
    int is_dead;
    int animation_frame;
    sfSprite *death_sprite;
    float marvin_animation_timer;
} marvin_t;

typedef struct {
    sfUint8 *pixels;
    int height;
    int width;
} frame_buffer_t;

typedef struct {
    unsigned size;
    sfColor color;
} size_color_t;

void framebuffer_drawsquare(
    frame_buffer_t *fb,
    unsigned int x, unsigned int y,
    size_color_t *param);
frame_buffer_t *framebuffer_create(int height, int width);
void framebuffer_destroy(frame_buffer_t *fb);
void analyse_events(sfRenderWindow *window, sfEvent *event, marvin_t *marvins);
void manage_mouse_click(sfRenderWindow *window,
    sfEvent *event, marvin_t *marvin);
static void move_rect(sfIntRect *rect, int offset, int max_value);
sfRenderWindow *initialize_window(int height, int width, char *window_name);
sfSprite *create_sprite(sfTexture *texture, sfIntRect *rect,
    int sfTrue_or_sfFalse);
void cleanup(frame_buffer_t *fb, sfTexture *Text,
    sfSprite *sprite, sfClock *clock);
void endscreen_screen(sfRenderWindow *window, int final_time);
int startgame_screen(sfRenderWindow *window);
int playgame(sfRenderWindow *window, int hard_mode);
void animate_explosion(float *explosion_timer, float delta_time,
    sfIntRect *death_rect, marvin_t *marvin);
void animate_marvins(float *marvin_timer, float delta_time,
    sfIntRect *rect, marvin_t *marvins);
void initialize_marvins(marvin_t *marvins, play_game_t values);
void move_marvin(marvin_t *marvins, float delta_time, int hard_mode);
char *my_str_cat(char *str1, char *str2);
void initialize_rects(play_game_t *values);

#endif
