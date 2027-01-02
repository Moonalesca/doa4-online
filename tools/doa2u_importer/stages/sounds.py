"""The stages' own sound effects and ambience, from DOA2U's env_*.wva files, as plain 16-bit WAV files.

A .wva file is a count, the place of each wave, and the waves: a head of 32 bytes (size, format, channels, rate, bytes a second,
bytes a block, bits), then Xbox ADPCM.
"""
import struct

from . import GAME_FILES, StageError

# stage: (file of its waves, {file name: (number of the wave, louder by, milliseconds the end is faded into the start)}).
# The loops keep both channels; every other sound is played from a place on the stage and becomes one channel.
LOOPS = ("sfx_gl_wind_blizzard.wav", "sfx_gl_wind_cave.wav", "sfx_bc_surf_loop.wav")
SOUNDS = {
    "01_frozen_peaks": ("env_GL.wva", {
        "sfx_gl_wind_blizzard.wav": (1, 1.40, 45),
        "sfx_gl_wind_cave.wav": (0, 1.30, 45),
        "sfx_gl_snow_step1.wav": (4, 0.95, 0),
        "sfx_gl_snow_step2.wav": (5, 0.95, 0),
        "sfx_gl_ice_scrape.wav": (6, 0.95, 0),
        "sfx_gl_snow_impact.wav": (12, 0.72, 0),
        "sfx_crystal_shatter.wav": (2, None, 0),
        "sfx_shard_bounce1.wav": (3, None, 0),
        "sfx_shard_bounce2.wav": (4, None, 0),
        "sfx_snowman_break.wav": (13, None, 0)}),
    "02_new_zack_island_bc": ("env_BC.wva", {
        "sfx_bc_surf_loop.wav": (5, None, 0),
        "sfx_bc_wave_swell.wav": (0, None, 0),
        "sfx_bc_gull1.wav": (1, None, 0),
        "sfx_bc_gull2.wav": (3, None, 0),
        "sfx_bc_coco_kick.wav": (6, None, 0),
        "sfx_bc_coco_bounce.wav": (7, None, 0),
        "sfx_bc_palm_shake.wav": (8, None, 0),
        "sfx_bc_splash.wav": (14, None, 0)}),
    "03_aquarium_sea": ("env_SEA.wva", {
        "sfx_sea_glass_hit.wav": (0, None, 0),
        "sfx_sea_chain_hit.wav": (1, None, 0),
        "sfx_sea_arch_hit.wav": (2, None, 0)}),
}

# The step sizes of IMA ADPCM, a published constant of the format (IMA Digital Audio Focus and Technical Working Group, 1992).
IMA_STEP = [
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
    157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
    3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767
]
IMA_IDX = [-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8]


LARGEST_RATE = 96000        # samples a second; the game's fastest wave has 32000


def decode_xbox_adpcm(data, ch, align):
    """The samples of all whole blocks, channels in turn: a block starts with one sample of each channel, then has 4-bit steps
    in words that take turns by channel."""
    out = []
    for off in range(0, len(data) - align + 1, align):
        preds = []
        idxs = []
        for c in range(ch):
            p, ix = struct.unpack_from('<hB', data, off + c * 4)
            preds.append(p)
            idxs.append(min(88, max(0, ix)))
        out.extend(preds)
        p_off = off + ch * 4
        nwords = (align - ch * 4) // (4 * ch)
        for w in range(nwords):
            ch_samps = [[] for _ in range(ch)]
            for c in range(ch):
                word = struct.unpack_from('<I', data, p_off + (w * ch + c) * 4)[0]
                pr = preds[c]; ix = idxs[c]
                for nib_i in range(8):
                    code = (word >> (nib_i * 4)) & 0xF
                    step = IMA_STEP[ix]
                    diff = step >> 3
                    if code & 1: diff += step >> 2
                    if code & 2: diff += step >> 1
                    if code & 4: diff += step
                    if code & 8: pr -= diff
                    else: pr += diff
                    pr = max(-32768, min(32767, pr))
                    ix = max(0, min(88, ix + IMA_IDX[code]))
                    ch_samps[c].append(pr)
                preds[c] = pr; idxs[c] = ix
            for k in range(8):
                for c in range(ch):
                    out.append(ch_samps[c][k])
    return out


def louder(samples, ch, rate, gain, fade_loop_ms):
    """The samples times `gain`; a loop also gets its end faded into its start and is shorter by that."""
    n_frames = len(samples) // ch
    arr = [max(-32767, min(32767, int(round(s * gain)))) for s in samples]
    if fade_loop_ms > 0 and n_frames > 256:
        # Seamless tiny crossfade at boundary for loop safety
        xf = min(n_frames // 8, int(rate * fade_loop_ms / 1000.0))
        for i in range(xf):
            t = i / float(xf)
            for c in range(ch):
                s0 = arr[i * ch + c]
                s1 = arr[(n_frames - xf + i) * ch + c]
                arr[i * ch + c] = int(round(s0 * t + s1 * (1.0 - t)))
        arr = arr[: (n_frames - xf) * ch]
    return arr


def wav(samples, ch, rate):
    pcm = struct.pack(f'<{len(samples)}h', *samples)
    return struct.pack('<4sI4s4sIHHIIHH4sI', b'RIFF', 36 + len(pcm), b'WAVE', b'fmt ', 16, 1, ch, rate, rate * ch * 2, ch * 2, 16,
                       b'data', len(pcm)) + pcm


def read_wave(wva, number):
    """(samples, channels, rate) of one wave. ValueError when the file does not hold it whole."""
    count = struct.unpack_from('<I', wva, 0)[0]
    if number >= count:
        raise ValueError("no wave %d" % number)
    at = struct.unpack_from('<I', wva, 4 + 4 * number)[0]
    size, fmt, ch, rate, _, align, _ = struct.unpack_from('<IHHIIHH', wva, at)
    if fmt != 0x69 or ch not in (1, 2) or align != 36 * ch or not 0 < rate <= LARGEST_RATE or at + 0x20 + size > len(wva):
        raise ValueError("wave %d is damaged" % number)
    return decode_xbox_adpcm(wva[at + 0x20:at + 0x20 + size], ch, align), ch, rate


def build_sounds(name, sources):
    """{file name: WAV file} of one of convert.STAGES."""
    if name not in SOUNDS:
        raise ValueError("no stage %r" % (name,))
    file, wanted = SOUNDS[name]
    wva, found = sources.doa2u(file), {}
    for out, (number, gain, fade) in wanted.items():
        try:
            samples, ch, rate = read_wave(wva, number)
        except (struct.error, ValueError) as e:
            raise StageError(GAME_FILES, file) from e
        if ch == 2 and out not in LOOPS:
            samples, ch = [(samples[2 * k] + samples[2 * k + 1]) // 2 for k in range(len(samples) // 2)], 1
        if gain is not None:
            samples = louder(samples, ch, rate, gain, fade)
        found[out] = wav(samples, ch, rate)
    return found
