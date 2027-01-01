// Source Code <Display Commander> // follow this order for includes in all files + add this comment at the top
#pragma once

// Libraries <Windows.h>
#include <Windows.h>

// Libraries <Windows>
#include <audioclient.h>
#include <audiopolicy.h>

// Volume and mute of the game's sound on Wine / Proton.
namespace modules::audio {

/** The volume of a session. Windows has it in the session itself; Wine gives it only to those who know the session's id. */
HRESULT GetSessionVolume(IAudioSessionManager2* manager, IAudioSessionControl* session, ISimpleAudioVolume** volume);

/** Wine only: gives the sound that the game opens from now on without a session id one, or nobody else could find its volume.
 * Call it again until there is an output device; does nothing once it is done. COM must be initialized. */
void GiveDefaultSessionAnId();

}  // namespace modules::audio
