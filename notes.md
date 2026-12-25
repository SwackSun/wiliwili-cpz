## HDMI playback on CardputerZero

- Fix blocky motion on affected H.264 streams by preserving the intended B-picture references for the bcm2835 hardware decoder. Compatible 1080p video continues to use native hardware playback.
- Reduce freezes when opening 1080p video. If the decoder cannot obtain enough memory, repeatedly returns pictures out of order or stops advancing with data buffered, the player retries the item at up to 720p. Your saved quality stays unchanged.
- Clear queued pictures when seeking so that old timestamps no longer block playback after a backward jump.

## Installation

Install the AArch64 package with `opkg install ./wiliwili-cpz_1.6.9_aarch64.ipk`. If you already have a 1.6.9 release candidate installed, use `opkg --force-downgrade install ./wiliwili-cpz_1.6.9_aarch64.ipk` because czlite's opkg ranks these candidate suffixes above 1.6.9.

The full source archive includes the port, pinned upstream sources, media patches, build inputs and license notices. To verify both downloads, place them next to SHA256SUMS and run `sha256sum -c SHA256SUMS`.
