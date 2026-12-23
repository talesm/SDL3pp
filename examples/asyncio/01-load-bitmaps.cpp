/**
 * @file 01-load-bitmaps.cpp
 *
 * Based on SDL3's load-bitmaps.c
 *
 * This example code loads a bitmap with asynchronous i/o and renders it.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#define SDL3PP_MAIN_USE_CLASS_CALLBACKS
#include <SDL3pp/SDL3pp.h>
#include <SDL3pp/SDL3pp_main.h>

using namespace std::literals;

struct Main : SDL::AppInterface
{
  static constexpr SDL::Point windowSz = {640, 480};

  SDL::Window window{"examples/asyncio/load-bitmaps", windowSz};
  SDL::Renderer renderer{window};
  SDL::AsyncIOQueue queue;

  static constexpr std::string_view pngs[] = {"sample.png",
                                              "gamepad_front.png",
                                              "speaker.png",
                                              "icon2x.png"};
  static constexpr size_t TOTAL_TEXTURES = std::size(pngs);
  std::array<SDL::Texture, TOTAL_TEXTURES> textures;
  SDL::FRect texture_rects[TOTAL_TEXTURES] = {
    {116, 156, 408, 167},
    {20, 200, 96, 60},
    {525, 180, 96, 96},
    {288, 375, 64, 64},
  };

  Main()
  {
    int i = 0;
    for (auto png : pngs) {
      auto path = std::format("{}../assets/{}", SDL::GetBasePath(), png);
      SDL::LoadFileAsync(path, queue, reinterpret_cast<void*>(i++));
    }
  }

  SDL::AppResult Iterate() final
  {
    if (auto outcome = queue.GetResult()) {
      if (outcome->result == SDL::ASYNCIO_COMPLETE) {
        auto i = reinterpret_cast<size_t>(outcome->userdata);
        if (i < TOTAL_TEXTURES) { // (just in case.)
          SDL::Surface surface{
            SDL::IOFromConstMem({outcome->buffer, outcome->bytes_transferred})};
          // the renderer is not multithreaded, so create the texture here once
          // the data loads
          textures[i] = SDL::CreateTextureFromSurface(renderer, surface);
        }
      }
      SDL::free(outcome->buffer);
    }

    renderer.SetDrawColor({0, 0, 0});
    renderer.RenderClear();

    for (size_t i = 0; i < TOTAL_TEXTURES; i++) {
      if (!textures[i]) continue;
      renderer.RenderTexture(textures[i], {}, texture_rects[i]);
    }

    renderer.Present();
    return SDL::APP_CONTINUE;
  }
};

SDL3PP_DEFINE_CLASS_CALLBACKS(Main,
                              SDL::INIT_VIDEO,
                              "Example Asyncio load bitmaps",
                              "1.0",
                              "com.example.asyncio-load-bitmaps")
