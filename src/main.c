#include "../include/defs.h"
#include "raylib.h"

#include <stdio.h>
#include <stdlib.h>

// resolution scale - changes with integer scaling
int window_scale = 2;

int window_width = GAME_WIDTH;
int window_height = GAME_HEIGHT;

int compute_scale(Rectangle *dest);

int compute_scale(Rectangle *dest) {
  *dest = (Rectangle){.x = 0.0f,
                      .y = 0.0f,
                      .width = (float)(GAME_WIDTH * window_scale),
                      .height = (float)(GAME_HEIGHT * window_scale)};

  SetWindowSize(GAME_WIDTH * window_scale, GAME_HEIGHT * window_scale);
  return 0;
}

int main(void) {
  SetConfigFlags(FLAG_WINDOW_HIGHDPI);

  InitWindow(window_width, window_height, WINDOW_TITLE);
  SetWindowMinSize(GAME_WIDTH, GAME_HEIGHT);
  SetTargetFPS(TARGET_FPS);

  Rectangle source_rect =
      (Rectangle){0.0f, 0.0f, (float)GAME_WIDTH, (float)-GAME_HEIGHT};
  Rectangle dest_rect;
  compute_scale(&dest_rect);

  RenderTexture2D target = LoadRenderTexture(GAME_WIDTH, GAME_HEIGHT);
  // should allow for sharp integer scaling of pixels
  SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

  while (!WindowShouldClose()) {
    // increase screen size
    if (IsKeyPressed(KEY_Z)) {
      window_scale =
          (window_scale < MAX_SCALE) ? window_scale + 1 : window_scale;
      compute_scale(&dest_rect);
    }

    // decrease screen size
    if (IsKeyPressed(KEY_X)) {
      window_scale = (window_scale > 1) ? window_scale - 1 : window_scale;
      compute_scale(&dest_rect);
    }

    BeginTextureMode(target);

    ClearBackground(GREEN);
    DrawText("BenStack's Adventure Game", 16, 16, 20, BLACK);
    printf("scale: %i\n", window_scale);

    EndTextureMode();

    BeginDrawing();

    ClearBackground(BLACK);
    DrawTexturePro(target.texture, source_rect, dest_rect,
                   (Vector2){0.0f, 0.0f}, 0.0f, WHITE);

    EndDrawing();
  }

  UnloadRenderTexture(target);
  CloseWindow();

  return EXIT_SUCCESS;
}
