//
// Copyright goblinhack@gmail.com
//

#include "my_audio.hpp"
#include "my_callstack.hpp"
#include "my_cpp_template.hpp"
#include "my_file.hpp"
#include "my_game.hpp"
#include "my_globals.hpp"
#include "my_main.hpp"
#include "my_ptrcheck.hpp"
#include "my_sdl_compat.hpp"
#include "my_sound.hpp"
#include "my_thing.hpp"
#include "my_types.hpp"

#include <array>
#include <atomic>
#include <cmath>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <map>
#include <pthread.h>
#include <csignal>
#include <stop_token>
#include <string>
#ifdef __APPLE__
#include <sys/_types/_sigset_t.h> // NOLINT
#endif
#ifndef _WIN32
#include <sys/signal.h> // NOLINT
#endif
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

static const auto max_channels = 16;

class Sound
{
public:
  Sound() = default;

  ~Sound()
  {
#ifdef USE_SDL3
    if (chunk != nullptr) {
      MIX_DestroyAudio(chunk);
    }
#else
    if (chunk != nullptr) {
      Mix_FreeChunk(chunk);
    }
#endif
    if (rw != nullptr) {
      SDL_RWclose(rw);
    }
    MYFREE(data);
  }

  //
  // How many instances of this sound are allowed to play at the same time.
  //
  int concurrent_max = {1};

  std::string name_alias;
  std::string name;
  SDL_RWops  *rw = {};
#ifdef USE_SDL3
  std::atomic< MIX_Audio * > chunk;
#else
  std::atomic< Mix_Chunk * > chunk;
#endif
  std::atomic< bool > decoded; // Set once decoding has finished, successfully or not
  uint8_t            *data = {};
  int                 len  = {};
  float               volume {};
};

static std::multimap< std::string, class Sound * > all;

//
// Sounds waiting to be decoded, in load order, and the thread that decodes them. Declared after "all" so
// that at exit the thread is stopped before the sounds go away.
//
static std::vector< Sound * > to_decode;

#if defined(WEB_BUILD) && ! defined(WEB_THREADS_BUILD)
//
// No jthread support
//
#else
static std::jthread decoder;
#endif

static void sound_decode(Sound *m)
{
#ifdef USE_SDL3
  m->chunk = MIX_LoadAudio_IO(audio_mixer_get(), m->rw, true /* predecode */, false /* we close the stream */);
#else
  m->chunk = Mix_LoadWAV_RW(m->rw, 0 /* A non-zero value mean is will automatically close/free the src for you. */);
#endif
  m->decoded = true;
}

void sounds_decode_start()
{
#if defined(WEB_BUILD) && ! defined(WEB_THREADS_BUILD)
  //
  // Single thread loading
  //
  for (auto *m : to_decode) {
    sound_decode(m);
  }
#else
  //
  // Multi thread loading
  //
  decoder = std::jthread([](const std::stop_token &stop) -> void {

#ifndef _WIN32
    //
    // Leave ctrl-c and friends to the main thread
    //
    sigset_t s = {}; // NOLINT
    sigemptyset(&s);
    sigaddset(&s, SIGINT);
    sigaddset(&s, SIGTERM);
    pthread_sigmask(SIG_BLOCK, &s, nullptr);
#endif

    for (auto *m : to_decode) {
      if (stop.stop_requested()) {
        return;
      }
      sound_decode(m);
    }
  });
#endif
}

static bool sound_init_done;

class Playing
{
public:
  std::string name_alias;
  int         volume {};
};

static std::unordered_map< int, Playing > already_playing;

#ifdef USE_SDL3
//
// SDL3_mixer has no channels; we make our own, each being a track.
//
static std::array< MIX_Track *, max_channels > tracks {};
#endif

static void sound_finished(int channel)
{
  //
  // Warning, not thread safe
  //
  //  DBG2("Sound channel %d finished", channel);
  if (channel != -1) {
    already_playing[ channel ].name_alias = "";
  }
}

#ifdef USE_SDL3
static void sound_track_stopped(void *userdata, MIX_Track * /*track*/) { sound_finished((int) (reinterpret_cast< intptr_t >(userdata))); }
#endif

[[nodiscard]] auto sound_init() -> bool
{
  TRACE();
#ifdef USE_SDL3
  for (size_t c = 0; c < max_channels; c++) {
    tracks[ c ] = MIX_CreateTrack(audio_mixer_get());
    if (tracks[ c ] == nullptr) {
      ERR("MIX_CreateTrack fail: %s", SDL_GetError());
      SDL_ClearError();
      return false;
    }
    MIX_SetTrackStoppedCallback(tracks[ c ], sound_track_stopped, reinterpret_cast< void * >((intptr_t) (c)));
  }
#else
  Mix_AllocateChannels(max_channels);
  Mix_ChannelFinished(sound_finished);
#endif

  sound_init_done = true;

  return true;
}

void sound_fade_out(Gamep g)
{
  TRACE();

#ifdef USE_SDL3
  for (size_t c = 0; c < max_channels; c++) {
    MIX_StopTrack(tracks[ c ], MIX_TrackMSToFrames(tracks[ c ], 1000));
  }
#else
  for (auto c = 0; c < max_channels; c++) {
    Mix_FadeOutChannel(c, 1000);
  }
#endif
}

//
// Must be called before the audio device is closed
//
void sounds_decode_stop()
{
#if defined(WEB_BUILD) && ! defined(WEB_THREADS_BUILD)
//
// Not supported
//
#else
  if (decoder.joinable()) {
    decoder.request_stop();
    if (decoder.get_id() == std::this_thread::get_id()) {
      decoder.detach(); // exiting from a crash on the decoder itself; cannot join ourselves
    } else {
      decoder.join();
    }
  }
#endif
}

void sound_fini()
{
  TRACE();

  log("FINI: sound fini");

  sounds_decode_stop();
  to_decode.clear();

  if (sound_init_done) {
    sound_init_done = false;

#ifdef USE_SDL3
    //
    // Stop and release the tracks before the sounds they may be playing.
    //
    for (auto &track : tracks) {
      if (track != nullptr) {
        MIX_DestroyTrack(track);
        track = nullptr;
      }
    }
#endif

    for (;;) {
      auto iter = all.begin();
      if (iter == all.end()) {
        break;
      }
      delete iter->second;
      iter = all.erase(iter);
    }
  }
  all.clear();
}

static auto find_one(const std::string &name_alias) -> Sound *
{
  TRACE();

  std::vector< Sound * > out;

  for (auto [ itr, rangeEnd ] = all.equal_range(name_alias); itr != rangeEnd; ++itr) {
    out.push_back(itr->second);
  }

  if (out.empty()) {
    return nullptr;
  }

  return rand_one_of(out);
}

[[nodiscard]] auto sound_load(float volume, const std::string &name, const std::string &name_alias, int concurrent_max) -> bool
{
  TRACE();

  auto *m = new Sound();

  m->name_alias     = name_alias;
  m->name           = name;
  m->volume         = volume;
  m->concurrent_max = concurrent_max;
  m->data           = file_load(name.c_str(), &m->len);
  if (m->data == nullptr) {
    ERR("cannot load sound [%s]", name.c_str());
    delete m;
    return false;
  }

#ifdef USE_SDL3
  m->rw = SDL_RWFromMem(m->data, (size_t) (m->len));
#else
  m->rw = SDL_RWFromMem(m->data, m->len);
#endif
  if (m->rw == nullptr) {
    ERR("SDL_RWFromMem fail [%s]: %s %s", name.c_str(), Mix_GetError(), SDL_GetError());
    SDL_ClearError();
    delete m;
    return false;
  }

  to_decode.push_back(m);
  all.insert(std::make_pair(name_alias, m));

  // DBG("Load %s", name.c_str());

  return true;
}

[[nodiscard]] static auto sound_play_internal(Gamep g, Levelsp v, Levelp l, const std::string &name_alias, class Sound *m, float scale,
                                              int loops, Thingp me) -> bool
{
  TRACE();

  //
  // Still being decoded? Stay quiet rather than stall the game.
  //
  if (! m->decoded) {
    return true;
  }

  auto *chunk = m->chunk.load();
  if (chunk == nullptr) {
    if (me != nullptr) {
      thing_err(g, v, l, me, "cannot find sound chunk %s", m->name_alias.c_str());
    } else {
      ERR("cannot find sound chunk %s", m->name_alias.c_str());
    }
    return false;
  }

  float volume = m->volume * scale * (((float) (game_sound_volume_get(g))) / ((float) (MIX_MAX_VOLUME)));
  volume *= MIX_MAX_VOLUME;

  if (volume <= 0) {
    return false;
  }

  //
  // Playing already? And louder?
  //
  int count = 0;
  for (const auto &p : already_playing) {
    if ((p.second.name_alias == name_alias) && ((float) (p.second.volume) >= volume)) {
      count++;
    }
  }

  // topcon("%s count %d concurrent_max %d", name_alias.c_str(), count, m->concurrent_max);
  if (count >= m->concurrent_max) {
    return true;
  }

#ifdef USE_SDL3
  //
  // Find a free track; this is what Mix_PlayChannel(-1,...) did for us.
  //
  int chan = -1;
  for (size_t c = 0; c < (size_t) (max_channels); c++) {
    if ((tracks[ c ] != nullptr) && ! MIX_TrackPlaying(tracks[ c ])) {
      chan = (int) (c);
      break;
    }
  }

  if (chan != -1) {
    auto            *track = tracks[ (size_t) (chan) ];
    SDL_PropertiesID const props = SDL_CreateProperties();
    SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, loops);
    if (! MIX_SetTrackAudio(track, chunk) || ! MIX_SetTrackGain(track, volume / (float) (MIX_MAX_VOLUME)) || ! MIX_PlayTrack(track, props)) {
      chan = -1;
    }
    SDL_DestroyProperties(props);
  }
#else
  Mix_VolumeChunk(chunk, (int) (volume));

  auto chan = Mix_PlayChannel(-1, chunk, loops);
#endif
  if (chan == -1) {
    if (me != nullptr) {
      THING_DBG(g, v, l, me, "could not play sound %s volume %d channel %d: %s", name_alias.c_str(), (int) (volume), chan, Mix_GetError());
    } else {
      DBG("could not play sound %s volume %d channel %d: %s", name_alias.c_str(), (int) (volume), chan, Mix_GetError());
    }
    return false;
  }

  Playing p;
  p.name_alias            = m->name_alias;
  p.volume                = (int) (volume);
  already_playing[ chan ] = p;

  if (me != nullptr) {
    THING_DBG(g, v, l, me, "play sound %s volume %d channel %d", name_alias.c_str(), (int) (volume), chan);
  } else {
    DBG("play sound %s volume %d channel %d", name_alias.c_str(), (int) (volume), chan);
  }

  return true;
}

[[nodiscard]] auto sound_play(Gamep g, Levelsp v, Levelp l, const std::string &name_alias, float scale, int loops, Thingp me) -> bool
{
  TRACE();

  if (scale <= 0) {
    return false;
  }

  if (game_state(g) == STATE_QUITTING) {
    return false;
  }

  //
  // No audio device; run silently rather than complaining about sounds we never loaded.
  //
  if (! audio_is_available() && ! g_opt_tests && ! g_opt_do_level_gen && ! g_opt_do_level_select_gen && ! g_opt_do_room_gen) {
    return false;
  }

  auto *sound = find_one(name_alias);
  if (sound == nullptr) {
    if (! g_opt_tests && ! g_opt_do_level_gen && ! g_opt_do_level_select_gen && ! g_opt_do_room_gen) {
      if (me != nullptr) {
        thing_err(g, v, l, me, "cannot find sound %s", name_alias.c_str());
      } else {
        ERR("cannot find sound %s", name_alias.c_str());
      }
    }
    return false;
  }

  if (g_opt_tests || g_opt_do_level_gen || g_opt_do_level_select_gen || g_opt_do_room_gen) {
    return true;
  }

  return sound_play_internal(g, v, l, name_alias, sound, scale, loops, me);
}

[[nodiscard]] auto sound_play(Gamep g, const std::string &name_alias, float scale, int loops) -> bool
{
  TRACE();

  if (scale <= 0) {
    return false;
  }

  if (game_state(g) == STATE_QUITTING) {
    return false;
  }

  //
  // No audio device; run silently rather than complaining about sounds we never loaded.
  //
  if (! audio_is_available() && ! g_opt_tests && ! g_opt_do_level_gen && ! g_opt_do_level_select_gen && ! g_opt_do_room_gen) {
    return false;
  }

  auto *sound = find_one(name_alias);
  if (sound == nullptr) {
    if (! g_opt_tests && ! g_opt_do_level_gen && ! g_opt_do_level_select_gen && ! g_opt_do_room_gen) {
      ERR("cannot find sound %s", name_alias.c_str());
    }
    return false;
  }

  if (g_opt_tests || g_opt_do_level_gen || g_opt_do_level_select_gen || g_opt_do_room_gen) {
    return true;
  }

  return sound_play_internal(g, nullptr, nullptr, name_alias, sound, scale, loops, nullptr);
}
