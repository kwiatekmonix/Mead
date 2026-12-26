# Mead

**[Paczka do instalacji na MPC](release/Mead_1.0.0_MPC.zip)** · **[Paczka DAW (Windows, Linux)](release/Mead_1.0.0_DAW.zip)** · **[Instrukcja obsługi (PL)](INSTRUKCJA.md)** · MIT

A drum room for sampled drums on the Akai MPC (insert effect). By Ml Dean.

Dry drum-machine samples have no acoustic space. Mead "re-records" them: virtual speakers in a modelled room,
picked up again by virtual microphones. No impulse responses are used.

![screen](screen.png)
![kick page](screen_kick.png)

- **Speakers:** low, mid and high (the input split in three bands), plus a gated kick speaker with its own mic.
- **Mics:** close, stereo overheads and stereo room mics.
- **Room:** Closet, Studio, Cellar or Hall; size, walls, decay, predelay.
- **LoFi:** sample rate, bits and output filter of an old sampler.
- **Blend:** parallel mix with the clean input.
- **Solo** buttons for every path.
- **Modes:** Live, Standard, Mix. Mix is the dense one, meant for bouncing.

The microphones and speakers are tuned by hand; they are not models of real products.

Engine load on a first generation MPC Live (one core, measured with a standalone test program): Live about 5 %,
Standard about 7 %, Mix about 26 %. In a busy project Mix can overload the MPC: use Standard while working and
Mix for the bounce.

Tried on a first generation MPC Live: it works.
Build with the [MPC Plugin SDK](https://github.com/inmusic-software/mpc-plugin-builder-sdk): put this folder in its
`plugins/` as `Mead`, run `python3 art.py` and `tools/build.py plugins/Mead`, then `python3 make_skin.py` and build again.
