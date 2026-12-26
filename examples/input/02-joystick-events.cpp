/**
 * @file 02-joystick-events.cpp
 *
 * Based on SDL3's joystick_events.c
 *
 * This example code looks for joystick input in the event handler, and
 * reports any changes as a flood of info.
 *
 * This code is public domain. Feel free to use it for any purpose!
 *
 * Joysticks are low-level interfaces: there's something with a bunch of
 * buttons, axes and hats, in no understood order or position. This is
 * a flexible interface, but you'll need to build some sort of configuration
 * UI to let people tell you what button, etc, does what. On top of this
 * interface, SDL offers the "gamepad" API, which works with lots of devices,
 * and knows how to map arbitrary buttons and such to look like an
 * Xbox/PlayStation/etc gamepad. This is easier, and better, for many games,
 * but isn't necessarily a good fit for complex apps and hardware. A flight
 * simulator, a realistic racing game, etc, might want the joystick interface
 * instead of gamepads.
 */
#define SDL3PP_MAIN_USE_CLASS_CALLBACKS
#include <list>
#include <SDL3pp/SDL3pp.h>
#include <SDL3pp/SDL3pp_main.h>

using namespace std::literals;

struct EventMessage
{
  std::string str;
  SDL::Color color;
  SDL::Nanoseconds start_ticks;
};

static std::string_view hat_state_string(Uint8 state)
{
  switch (state) {
  case SDL::HAT_CENTERED: return "CENTERED";
  case SDL::HAT_UP: return "UP";
  case SDL::HAT_RIGHT: return "RIGHT";
  case SDL::HAT_DOWN: return "DOWN";
  case SDL::HAT_LEFT: return "LEFT";
  case SDL::HAT_RIGHTUP: return "RIGHT+UP";
  case SDL::HAT_RIGHTDOWN: return "RIGHT+DOWN";
  case SDL::HAT_LEFTUP: return "LEFT+UP";
  case SDL::HAT_LEFTDOWN: return "LEFT+DOWN";
  default: break;
  }
  return "UNKNOWN";
}

static std::string_view battery_state_string(SDL::PowerState state)
{
  switch (state) {
  case SDL::POWERSTATE_ERROR: return "ERROR";
  case SDL::POWERSTATE_UNKNOWN: return "UNKNOWN";
  case SDL::POWERSTATE_ON_BATTERY: return "ON_BATTERY";
  case SDL::POWERSTATE_NO_BATTERY: return "NO_BATTERY";
  case SDL::POWERSTATE_CHARGING: return "CHARGING";
  case SDL::POWERSTATE_CHARGED: return "CHARGED";
  default: break;
  }
  return "UNKNOWN";
}

struct Main : SDL::AppInterface
{
  static constexpr SDL::Point windowSz = {640, 480};
  static constexpr SDL::Milliseconds MOTION_EVENT_COOLDOWN{100};

  SDL::Window window{
    SDL::CreateWindowAndRenderer("examples/input/joystick-events",
                                 windowSz,
                                 SDL_WINDOW_RESIZABLE,
                                 nullptr)};
  SDL::RendererRef renderer{window.GetRenderer()};
  SDL::Color colors[64];
  std::list<EventMessage> messages;

  Main()
  {
    colors[0] = {255, 255, 255, 255};
    for (int i = 1; i < SDL::arraysize(colors); ++i) {
      colors[i].r = SDL::rand(255);
      colors[i].g = SDL::rand(255);
      colors[i].b = SDL::rand(255);
      colors[i].a = 255;
    }
    add_message(0, "Please plug in a joystick.");
  }

  void add_message(unsigned jid, std::string_view fmt, auto&&... args)
  {
    EventMessage msg;
    msg.color = colors[static_cast<size_t>(jid) % SDL::arraysize(colors)];
    msg.start_ticks = SDL::GetTicks();
    msg.str = std::vformat(fmt, std::make_format_args(args...));
    messages.emplace_back(std::move(msg));
  }

  SDL::AppResult Event(const SDL::Event& ev) final
  {
    if (ev.type == SDL::EVENT_QUIT) return SDL::APP_SUCCESS;
    if (ev.type == SDL::EVENT_JOYSTICK_ADDED) {
      auto which = ev.jdevice.which;
      if (auto joystick = SDL::OpenJoystick(which)) {
        add_message(which,
                    "Joystick #{} ('{}') added.",
                    static_cast<unsigned int>(which),
                    joystick.GetName());
        joystick.release(); // don't close it, we just want to know it's there.
      } else {
        add_message(which,
                    "Joystick #{} added, but not opened: {}",
                    static_cast<unsigned int>(which),
                    SDL::GetError());
      }
    } else if (ev.type == SDL::EVENT_JOYSTICK_REMOVED) {
      auto which = ev.jdevice.which;
      if (auto joystick = SDL::GetJoystickFromID(which)) {
        joystick.Close(); // close it was unplugged.
      }
      add_message(
        which, "Joystick #{} removed.", static_cast<unsigned int>(which));
    } else if (ev.type == SDL::EVENT_JOYSTICK_AXIS_MOTION) {
      // these are spammy, only show every X milliseconds.
      static SDL::Nanoseconds axis_motion_cooldown_time;
      auto now = SDL::GetTicks();
      if (now >= axis_motion_cooldown_time) {
        auto which = ev.jaxis.which;
        axis_motion_cooldown_time = now + MOTION_EVENT_COOLDOWN;
        add_message(which,
                    "Joystick #{} axis {} -> {}",
                    static_cast<unsigned int>(which),
                    ev.jaxis.axis,
                    ev.jaxis.value);
      }
    } else if (ev.type == SDL::EVENT_JOYSTICK_BALL_MOTION) {
      // these are spammy, only show every X milliseconds.
      static SDL::Nanoseconds ball_motion_cooldown_time;
      auto now = SDL::GetTicks();
      if (now >= ball_motion_cooldown_time) {
        auto which = ev.jball.which;
        ball_motion_cooldown_time = now + MOTION_EVENT_COOLDOWN;
        add_message(which,
                    "Joystick #{} ball {} -> {},{}",
                    static_cast<unsigned int>(which),
                    ev.jball.ball,
                    ev.jball.xrel,
                    ev.jball.yrel);
      }
    } else if (ev.type == SDL::EVENT_JOYSTICK_HAT_MOTION) {
      auto which = ev.jhat.which;
      add_message(which,
                  "Joystick #{} hat {} -> {}",
                  static_cast<unsigned int>(which),
                  ev.jhat.hat,
                  hat_state_string(ev.jhat.value));
    } else if ((ev.type == SDL::EVENT_JOYSTICK_BUTTON_UP) ||
               (ev.type == SDL::EVENT_JOYSTICK_BUTTON_DOWN)) {
      auto which = ev.jbutton.which;
      add_message(which,
                  "Joystick #{} button {} -> {}",
                  static_cast<unsigned int>(which),
                  ev.jbutton.button,
                  ev.jbutton.down ? "PRESSED" : "RELEASED");
    } else if (ev.type == SDL::EVENT_JOYSTICK_BATTERY_UPDATED) {
      auto which = ev.jbattery.which;
      add_message(which,
                  "Joystick #{} battery -> {} - {}%",
                  static_cast<unsigned int>(which),
                  battery_state_string(ev.jbattery.state),
                  ev.jbattery.percent);
    }

    return SDL::APP_CONTINUE;
  }

  SDL::AppResult Iterate() final
  {
    const auto now = SDL::GetTicks();
    const SDL::Nanoseconds msg_lifetime = SDL::Milliseconds(3500);

    renderer.SetDrawColor(SDL::Color{0, 0, 0, 255});
    renderer.RenderClear();

    float prev_y = 0.0f;
    std::vector<decltype(messages)::iterator> to_remove;
    for (auto it = messages.begin(); it != messages.end(); ++it) {
      const auto life_percent =
        ((now - it->start_ticks) * 256 / msg_lifetime) / 256.0f;
      if (life_percent >= 1.0f) { // msg is done.
        to_remove.emplace_back(it);
        continue;
      }
      SDL::FPoint p;
      p.x =
        (windowSz.x - (it->str.size() * SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE)) /
        2.0f;
      p.y = windowSz.y * life_percent;
      if ((prev_y != 0.0f) &&
          ((prev_y - p.y) - SDL::DEBUG_TEXT_FONT_CHARACTER_SIZE < 2)) {
        it->start_ticks = now;
        break;
      }
      auto c = it->color;
      c.a = static_cast<Uint8>(c.a * (1.0f - (life_percent / 256.0f)));
      renderer.SetDrawColor(c);
      renderer.RenderDebugText(p, it->str);
      prev_y = p.y;
    }
    for (auto it : to_remove) messages.erase(it);

    renderer.Present();
    return SDL::APP_CONTINUE;
  }
};

SDL3PP_DEFINE_CLASS_CALLBACKS(Main,
                              SDL::INIT_VIDEO | SDL::INIT_JOYSTICK,
                              "Example Joystick Events",
                              "1.0",
                              "com.example.input.joystick-events")
