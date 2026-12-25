About
------
A game about sacrifice - specifically, yours...

Sacrecant is a turn-based roguelike in which you sacrifice build quality in return for spell-casting power. Would you give up a leg to learn necromancy? Take double damage to cast arcane fire? It's a race to the bottom to see how much you're willing to make your sorcerer suffer...

Builds
------

### Latest commit

| Platform | Package | Status | Download |
|---|---|---|---|
| Linux (Debian, Ubuntu) | .deb | [![Linux (Debian, Ubuntu)](https://github.com/goblinhack/sacrecant/actions/workflows/package-deb.yml/badge.svg?branch=main)](https://github.com/goblinhack/sacrecant/actions/workflows/package-deb.yml) | [Download](https://github.com/goblinhack/sacrecant/releases/download/nightly/sacrecant-linux-amd64.deb) |
| Linux (Snap) | .snap | [![Linux (Snap)](https://github.com/goblinhack/sacrecant/actions/workflows/package-snap.yml/badge.svg?branch=main)](https://github.com/goblinhack/sacrecant/actions/workflows/package-snap.yml) | [Download](https://github.com/goblinhack/sacrecant/releases/download/nightly/sacrecant-linux-amd64.snap) |
| Bazzite, Steam Deck (Flatpak) | .flatpak | [![Bazzite, Steam Deck (Flatpak)](https://github.com/goblinhack/sacrecant/actions/workflows/package-flatpak.yml/badge.svg?branch=main)](https://github.com/goblinhack/sacrecant/actions/workflows/package-flatpak.yml) | [Download](https://github.com/goblinhack/sacrecant/releases/download/nightly/sacrecant-linux.flatpak) |
| macOS (Apple silicon) | .dmg | [![macOS](https://github.com/goblinhack/sacrecant/actions/workflows/package-macos.yml/badge.svg?branch=main)](https://github.com/goblinhack/sacrecant/actions/workflows/package-macos.yml) | [Download](https://github.com/goblinhack/sacrecant/releases/download/nightly/sacrecant-macos-arm64.dmg) |
| Windows x64 | installer .exe | [![Windows x64](https://github.com/goblinhack/sacrecant/actions/workflows/package-windows.yml/badge.svg?branch=main)](https://github.com/goblinhack/sacrecant/actions/workflows/package-windows.yml) | [Download](https://github.com/goblinhack/sacrecant/releases/download/nightly/sacrecant-windows-x64.exe) |
| Windows ARM64 | installer .exe | [![Windows ARM64](https://github.com/goblinhack/sacrecant/actions/workflows/package-windows-arm64.yml/badge.svg?branch=main)](https://github.com/goblinhack/sacrecant/actions/workflows/package-windows-arm64.yml) | [Download](https://github.com/goblinhack/sacrecant/releases/download/nightly/sacrecant-windows-arm64.exe) |

### Latest release ![version](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/version.svg)

| Platform | Package | Status | Download |
|---|---|---|---|
| Linux (Debian, Ubuntu) | .deb | [![Linux (Debian, Ubuntu) release](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/status-deb.svg)](https://github.com/goblinhack/sacrecant/releases/latest) | [Download](https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-linux-amd64.deb) |
| Linux (Snap) | .snap | [![Linux (Snap) release](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/status-snap.svg)](https://github.com/goblinhack/sacrecant/releases/latest) | [Download](https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-linux-amd64.snap) |
| Bazzite, Steam Deck (Flatpak) | .flatpak | [![Bazzite, Steam Deck (Flatpak) release](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/status-flatpak.svg)](https://github.com/goblinhack/sacrecant/releases/latest) | [Download](https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-linux.flatpak) |
| macOS (Apple silicon) | .dmg | [![macOS (Apple silicon) release](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/status-macos.svg)](https://github.com/goblinhack/sacrecant/releases/latest) | [Download](https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-macos-arm64.dmg) |
| Windows x64 | installer .exe | [![Windows x64 release](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/status-windows.svg)](https://github.com/goblinhack/sacrecant/releases/latest) | [Download](https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-windows-x64.exe) |
| Windows ARM64 | installer .exe | [![Windows ARM64 release](https://raw.githubusercontent.com/goblinhack/sacrecant/badges/status-windows-arm64.svg)](https://github.com/goblinhack/sacrecant/releases/latest) | [Download](https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-windows-arm64.exe) |

<p align="center">
<img alt="Pixel art" src="data/pics/screenshot.1.png">
<img alt="Pixel art" src="data/pics/screenshot.2.png">
<img alt="Pixel art" src="data/pics/screenshot.3.png">
<img alt="Pixel art" src="data/pics/screenshot.4.png">
<img alt="Pixel art" src="data/pics/screenshot.5.png">
</p>

Mac Install
===========
If you trust this developer, me. Click Done, not Move to Bin, then:

Make sure Sacrecant has been copied to Applications, and try to open it once.
Go to System Settings → Privacy & Security and scroll down to Security.
Next to the message about Sacrecant, click Open Anyway and confirm with your password or Touch ID.

You only need to do this once for that copy. Or, in Terminal, you can remove the download flag that triggers the check:

```
xattr -dr com.apple.quarantine /Applications/Sacrecant.app
```

Your players will see the same warning. Removing it for normal downloads needs a paid Apple Developer account, so the app can be signed and notarised. The ad-hoc signature my packaging script adds doesn't do that.

Without an account, another option is to offer a Terminal install, since files fetched with curl aren't normally flagged:

```
curl -L -o /tmp/sacrecant.dmg https://github.com/goblinhack/sacrecant/releases/latest/download/sacrecant-macos-arm64.dmg
hdiutil attach /tmp/sacrecant.dmg
cp -R /Volumes/Sacrecant/Sacrecant.app /Applications/
hdiutil detach /Volumes/Sacrecant
```

This skips Apple's malware check, so users are relying on trust in you and your GitHub releases. Say so wherever you publish it. I can add a short "Installing on macOS" section to your README with these steps if you like.

Music
-----
- Main music by the amazing C.E.McGill and
- Markus Heichelbech (deceased senior technician): [found here](http://nosoapradio.us)
<!-- and https://drive.google.com/drive/folders/0B_fD62tSeGaVRlBaZWJwS29JSnM -->

Sound effects
-------------
- Woman humming sound [found here](https://freesound.org/people/Pennywind/)
- 8 bit sounds [found here](https://soundsbydane.itch.io/8-bit-sound-pack)
- Bogland ambience [found here](https://freesound.org/people/Patrick_Corra/)
- Dungeon ambience [found here](https://freesound.org/people/Sclolex/)
- Falling sound [found here](https://freesound.org/people/nomiqbomi/)
- Fire sounds based on work by VlatkoBlazek [found here](https://freesound.org/people/VlatkoBlazek/)
- Footstep by Rico Casazza [found here](https://freesound.org/people/Rico_Casazza/)
- Graveyard ambience [found here](https://freesound.org/people/phoenixsoftware/)
- item collect [found here](https://freesound.org/people/mrickey13/)
- Leaves rustling sound [found here](https://freesound.org/people/AardsReal/)
- Level enter sound [found here](https://freesound.org/people/bennynz/)
- Level enter sound [found here](https://freesound.org/people/univ_lyon3/)
- Monster death by Michel88 [found here](https://freesound.org/people/Michel88/)
- Monster sound [found here](https://freesound.org/people/cylon8472/)
- Monster sound [found here](https://freesound.org/people/NicknameLarry/)
- Nethervoid ambience [found here](https://freesound.org/people/Sonicfreak/)
- Oof sound buy xtragmr [found here](https://freesound.org/people/xtrgamr/)
- Rock grind sounds based on work by guterton [found here](https://freesound.org/people/guterton.wav/)
- Shatter sound [found here](https://freesound.org/people/ccen18/)
- Slime by Konstati [found here](https://freesound.org/people/konstati/)
- Slime by wubitog [found here](https://freesound.org/people/wubitog/)
- Slime by Zuzek06 [found here](https://freesound.org/people/Zuzek06/)
- Underhell ambience [found here](https://freesound.org/people/looplicator/)
- Water splash by launemax [found here](https://freesound.org/people/launemax/)
- Power up by GameAudio [found here](https://freesound.org/people/GameAudio/)
- bell sound by TommasoMotteran [found here](https://freesound.org/people/TommasoMotteran/)
