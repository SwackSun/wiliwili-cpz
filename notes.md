Full-screen HDMI playback now clears the background around wide, portrait and square videos. If audio resumes after buffering while the picture stays frozen, the player can reopen the current item at its playback position. Replay from the end works with the media key, the on-screen playback control and single-item looping.

Open an episode, season or live room directly with `--ep`, `--season` or `--live`. In device tests, an anime episode and a movie resumed near the interrupted position after network loss. The live player rejoined the stream after connectivity returned.

**Known issues.** Some 1080p HDMI videos can freeze shortly after opening, with audio and video both stopped even when data is buffered. On the tested collection, an exact seek to 12 seconds restored playback in all three trials. The same collection opened at 720p. A forced keyframe-only seek to the end of a long video can also stall. A subsequent exact seek may restore picture without audio.

Install the AArch64 IPK with `opkg install ./wiliwili-cpz_1.6.8_aarch64.ipk`. If the installed version is 1.6.8.rc1 or 1.6.8.rc2, use `opkg --force-downgrade install ./wiliwili-cpz_1.6.8_aarch64.ipk`; czlite's opkg orders these candidate suffixes above 1.6.8.

The full source archive includes the port, pinned upstream sources, media patches, build inputs and license notices. Download both archives and SHA256SUMS, then run `sha256sum -c SHA256SUMS`.
