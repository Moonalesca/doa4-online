"""The three Dead or Alive 2 Ultimate stages, made from the player's own files.

Modules: tables (the number tables, read from the player's DOA2U and DOA4 files), motion (motion.bin, the tables the game
needs while a stage runs), convert (stage.tp and stage_dat.bin of a stage; its parts are doa2u_stage, moving, floor,
doa4_stage, and hd_gl, hd_bc, hd_sea for upscaled pictures), sounds (the sound files), pack (the packed form of the two
stage files), kept (the form of the DOA2U files that are kept), run (the command that makes the finished set), upscale (the command
that has the pictures upscaled and adds them to the finished set). They need numpy and Pillow, which the importer's own Python has; the costume import does not load
them.
"""

# The codes of the `@refused <code> <text>` line of the commands `stages` and `upscale`.
# LOCKED: another run holds the lock, or a file is in use. NO_LOCK: there can be no lock where the user data is, so waiting does not help.
OTHER_VERSION, MISSING_FILE, GAME_FILES, NO_SPACE, LOCKED, NO_LOCK, FAILED = (
    "other-version", "missing-file", "game-files", "no-space", "locked", "no-lock", "failed")
# Only of `upscale`: no graphics chip that the upscaler can use, more than a tenth of the pictures wrong, the upscaler does not work.
NO_GPU, TOO_MANY_BAD, UPSCALER_FAILED = "no-gpu", "too-many-bad", "upscaler-failed"
REFUSAL_CODES = (OTHER_VERSION, MISSING_FILE, GAME_FILES, NO_SPACE, LOCKED, NO_LOCK, FAILED, NO_GPU, TOO_MANY_BAD, UPSCALER_FAILED)


class StagesRefused(Exception):
    """The stage import refuses its input. `code` is one of REFUSAL_CODES, `text` says what it is about."""

    def __init__(self, code, text):
        if code not in REFUSAL_CODES:
            raise ValueError("unknown refusal code %r" % (code,))
        super().__init__("%s: %s" % (code, text))
        self.code = code
        self.text = text


StageError = StagesRefused      # the converter's name for it
