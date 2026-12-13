# Speedify — v1.0.0

Adds two custom speed portals (5x and 6x) beside Geometry Dash's built-in 1x-4x portals. The added speed is applied to the player's effective movement multiplier inside `PlayerObject::update`; the native portals remain native and clear Speedify's extra multiplier.

Geode SDK: v6.1.0  
Geometry Dash: 2.2091  
Mod ID: tobyadd.speedify

The automated workflow creates iOS, Android32, Android64, Windows64 and macOS packages, plus a Windows64 copy for Linux/Wine compatibility. It cannot create native Win32 or native Linux builds with the official Geode build action. This source has not yet been compiled or play-tested in-game.
