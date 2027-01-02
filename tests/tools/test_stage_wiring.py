"""What the DOA2U stages' game code must keep, where no host test reaches (it needs the running game).

  music    DOA4's own music plays on these stages: the stage code has no music player, and never mutes the game's music
  tables   a stage whose motion.bin is missing or bad is left out before it takes a place in the list, and says why
  folders  a stage file directly in custom_stages is not used, and one log line says what a stage needs
  set      a finished import is put in place before the installed set is opened, and neither happens in a game with others
  volume   the stages' sounds follow the game's effects volume
  sounds   the first sound starts the mixer, on every system, and it ends before the game's own audio
  names    no path is turned into text in the Windows code page, which throws for a name that the code page does not hold
  idle     while no stage is listed, every hook does the game's own work and nothing else
  gate     every hook, and every function that another file's hook calls, asks first whether the stages may act here
  disc     what is copied from a disc image is what the importer keeps for later
  way back every place that puts Tatami back, and the replay rule after a fight
  upscale  the background upscaling: where it is made, everything it ends for, and that nothing waits for it

Run: py -3 -I tests/tools/test_stage_wiring.py
"""
import glob
import os
import re
import sys
import unittest

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "tools")))
from doa2u_importer.stages import kept  # noqa: E402  (it needs no numpy)

SRC = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "src"))


def code(name):
    """The file without its // comments, all blanks as one space."""
    with open(os.path.join(SRC, name), encoding="utf-8") as f:
        return re.sub(r"\s+", " ", re.sub(r"//[^\n]*", "", f.read()))


class StageWiring(unittest.TestCase):
    def test_no_music_player(self):
        files = sorted(os.path.basename(p) for p in glob.glob(os.path.join(SRC, "doa4_doa2u_*")) if not p.endswith("_copies.cpp"))
        self.assertIn("doa4_doa2u_stages.cpp", files)
        self.assertIn("doa4_doa2u_stages.h", files)
        for name in files:
            self.assertNotRegex(code(name).lower(), r"bgm|\badx|doa2u_adx", name)
        self.assertEqual(code("doa4_music_mute_hooks.cpp").count("doa2u_stages::"), 1)

    def test_a_stage_without_tables_takes_no_place(self):
        text = code("doa4_doa2u_stages.cpp")
        self.assertRegex(text, r"std::vector<OpenStage> OpenStages\(StageSet set\) \{ "
                         r"for \(const std::string& problem : set\.problems\) REXLOG_WARN\([^;]*problem\); std::vector<OpenStage> out; "
                         r"for \(StageFiles& stage : set\.stages\) \{ "
                         r"auto tp = OpenStageFile\(stage\.tp\), dat = OpenStageFile\(stage\.dat\); if \(!tp \|\| !dat\) continue; std::string why; "
                         r"uint32_t kind = 0u; "
                         r"if \(!ReadStageKind\(\*dat, &kind, &why\) \|\| !g_tables\.Load\(stage\.motion, kind, &why\)\) \{ REXLOG_WARN\([^;]*stage\.name, why\); continue; \} "
                         r"out\.push_back\(\{std::move\(stage\), std::move\(tp\), std::move\(dat\)\}\); \} return out; \}")
        install = text[text.index("ListedStages Install("):text.index("void OnStageListInit(")]
        loop = install[install.index("for (const OpenStage& stage : stages) {"):]
        for taken in ("free_pairs[pair_cursor++]", "replacements.push_back", "g_slots.push_back", "LoadStageSounds(stage.files)"):
            self.assertIn(taken, loop)
            self.assertEqual(text.count(taken), loop.count(taken), taken)
        self.assertEqual(text.count("g_slots.push_back"), 1)
        self.assertEqual(re.findall(r"\bstages = ([^;]*);", install),
                         ['OpenStages(FolderStageSet(custom_dir / "slots", kSoundNames))', "OpenStages(installed_set())"])
        self.assertEqual(text.count("g_tables.Load("), 1)
        # the kind of stage is told only when the whole of its data file is right
        self.assertRegex(text, r"\*why = StageDataProblem\(bytes\); if \(!why->empty\(\)\) \{ [^{}]*return false; \} "
                         r"\*kind = guards::ReadBe32\(bytes\.data\(\), 0x38u\); return true; \}")

    def test_only_stage_folders_are_read(self):
        text = code("doa4_doa2u_stages.cpp")
        install = text[text.index("ListedStages Install("):text.index("void OnStageListInit(")]
        self.assertEqual(install.count("replacements.push_back"), 2)
        self.assertGreater(install.index("replacements.push_back"), install.index("for (const OpenStage& stage : stages) {"))
        loose = install[install.index("ForEachEntry(custom_dir, "):install.index('custom_dir / "slots"')]
        self.assertRegex(loose, r"REXLOG_WARN\([^;]*is not used: a stage needs its own folder[^;]*motion\.bin[^;]*; return false; \}")
        self.assertNotIn("Open(", loose)

    # ---- the player's own set (src/doa4_doa2u_stage_library.h) ----

    def test_a_finished_import_is_put_in_place_first(self):
        app = code("dead_or_alive_4_app.h")
        setup = app[app.index("OnPostSetup: runtime ready"):]
        # and what was listed is kept, before the flag that others wait for
        self.assertIn("SetUpTitleWord(title); SetUpStageProcess(); CompleteStageSwap(); stages_listed_ = doa4::doa2u_stages::Install( "
                      "title.GetFileSystem(), std::filesystem::absolute(title.GetTitlePaths().game_root.Get()), "
                      "title.GetMembase().TranslateVirtual<uint8_t*>(0), [this] { return InstalledStages(); }); stages_swap_done_ = true;", setup)
        self.assertEqual(app.count("CompleteStageSwap()"), 2)
        self.assertEqual(app.count("kStageSwap"), 1)
        # the player's own game only: no session, and no DOA4_NP, so no recording and no replay either
        self.assertRegex(app, r"void CompleteStageSwap\(\) \{ "
                         r"if \(!session_\.has_value\(\) && kind_ == doa4::colour_costumes::ProcessKind::kLobby\) \{ "
                         r"stages_swap_problem_ = doa4::doa2u_import::CompleteSwapAtStartFor\( doa4::doa2u_import::kStageSwap, UserData\(\), "
                         r"\[\]\(const std::string& line\) \{ REXLOG_INFO\([^;]*, line\); \}, \{\}\); "
                         r"if \(!stages_swap_problem_\.empty\(\)\) \{ REXLOG_WARN\([^;]*stages_swap_problem_\); \} \} \}")
        self.assertEqual(app.count("stages_swap_done_ = true;"), 1)

    def test_a_doa2u_start_waits_for_both_swaps(self):
        app = code("dead_or_alive_4_app.h")
        self.assertIn("bool Doa2uSwapsDone() const { return doa2u_swap_done_.load() && stages_swap_done_.load(); }", app)
        flow = app[app.index("Flow* EnsureDoa2uFlow() {"):app.index("bool Doa2uImportBusy() const")]
        self.assertIn("fx.swap_done = [this] { return Doa2uSwapsDone(); };", flow)
        # the setup screens and the menu's section are the only readers of the flags
        self.assertEqual(app.count("doa2u_swap_done_.load()"), 1)
        self.assertEqual(app.count("stages_swap_done_.load()"), 1)

    def test_what_extras_says_is_read_once_after_each_run(self):
        app = code("dead_or_alive_4_app.h")
        info = app[app.index("Doa2uImportInfo Doa2uMenuInfo() {"):]
        info = info[:info.index("return info;")]
        self.assertIn("if (Doa2uSwapsDone() && doa2u_section_for_ != flow.results()) {", info)
        inside, after = info.split("doa4::MenuHost::Doa2uImportInfo info = doa2u_info_;")
        self.assertIn("doa2u_section_for_ = flow.results(); doa2u_info_.section = doa4::doa2u_import::ReadSection( user_data_, "
                      "ExeFolder(), doa4::doa2u_importer::GameReleasePin(), {.swap_problem = doa2u_swap_problem_, "
                      ".stages_swap_problem = stages_swap_problem_, .stages_damaged = stages_damaged_, "
                      ".custom_stages = stages_listed_.custom}, flow.answered()); }", inside)
        # One call in Doa2uMenuInfo (gated by doa2u_section_for_), one in ComputeImportNoticeText (start-up & flow completions).
        self.assertEqual(app.count("ReadSection("), 2)
        self.assertEqual(app.count("ComputeImportNoticeText("), 3)  # definition, StartImportNotice, PollUpdateNotice transition
        self.assertNotRegex(after, "ReadSection|ReimportNote|StagesCurrent|exists")  # every frame
        # the copy of the last import is filled in only once and never over one the player picked
        self.assertIn("if (!doa2u_section_for_ && flow.stage() == doa4::doa2u_import::Stage::kChoose && flow.source().empty()) {", inside)
        self.assertEqual(app.count("stages_damaged_ = "), 2)
        self.assertIn("LoadStageSet(UserData(), textures); stages_damaged_ = !set.problems.empty();", app)

    def test_the_menu_offers_and_starts_the_stage_update(self):
        menu, view = code("doa4_menu.cpp"), code("doa4_doa2u_import_view.cpp")
        self.assertIn("if (doa2u_import::UpdateOffered(info.section)) hooks.update_stages = [this] { StartDoa2uImport(true); };", menu)
        self.assertIn("hooks.start_import = [this] { StartDoa2uImport(false); };", menu)
        self.assertIn("hooks.notes = doa2u_import::SectionNotes(info.section, flow.result() ? &*flow.result() : nullptr);", menu)
        start = menu[menu.index("void MenuDialog::StartDoa2uImport(bool stage_update) {"):menu.index("void MenuDialog::DrawDoa3Import()")]
        self.assertLess(start.index("Doa2uImportEnabled(&"), start.index("if (stage_update) { host_.doa2u_import->StartStageUpdate("))
        self.assertLess(start.index("if (!costumes_ok)"), start.index("if (stage_update) { host_.doa2u_import->StartStageUpdate("))
        self.assertIn("} else { host_.doa2u_import->Start(", start)
        # a restart is offered for whatever waits, and what an import came to is coloured line by line
        self.assertNotRegex(view, r"\bOutcome::kReady\b")
        self.assertIn("if (restart && hooks.restart && ImGui::Button(", view)
        self.assertIn("const bool restart = flow.result() && flow.result()->restart_needed;", view)
        self.assertIn("for (const ResultLine& line : flow.ResultScreen()) Wrapped(line.text, line.good ? &green : &red);", view)
        # a stage update does not use the chosen copy, so it is not shown while one runs
        self.assertIn("if (flow.update()) { Wrapped(std::string(kUpdatingLine)); } else { DrawDoa2uChosenLine(flow); }", view)

    def test_the_installed_set_is_read_only_when_it_is_needed(self):
        app, text = code("dead_or_alive_4_app.h"), code("doa4_doa2u_stages.cpp")
        self.assertEqual(app.count("InstalledStages()"), 2)
        self.assertEqual(app.count("LoadStageSet("), 1)
        self.assertRegex(app, r"StageSet InstalledStages\(\) \{ [^}]*StageTexturesOf\(setting, &known\); if \(!known\) \{ REXLOG_WARN\([^;]*setting\); \} "
                         r"[^}]*LoadStageSet\(UserData\(\), textures\);")
        self.assertIn('"doa4_doa2u_stage_textures", "upscaled", "DOA4"', code("doa4_cvars.cpp").replace("(doa4_doa2u_stage_textures,", '("doa4_doa2u_stage_textures",'))
        # after the first line of Install, which test_the_gate_is_one_place pins; the folders of a self-built game come first
        self.assertEqual(text.count("installed_set"), 2)
        self.assertRegex(text, r"if \(listed\.custom\) \{ REXLOG_INFO\([^;]*\); \} \} if \(stages\.empty\(\)\) stages = OpenStages\(installed_set\(\)\); "
                         r"if \(stages\.empty\(\)\) return listed; const fs::path stg_path")

    def test_what_was_listed_is_answered(self):
        text = code("doa4_doa2u_stages.cpp")
        install = text[text.index("ListedStages Install("):text.index("namespace { uint32_t BuildDoa2uRowBuffer(")]
        after = install[install.index("ListedStages listed;"):]
        self.assertEqual(after.count("listed.names"), 1)
        # the stages that have a place, which a failure takes away again: that path and every other early one name none
        self.assertTrue(after.rstrip().endswith("for (const auto& slot : g_slots) listed.names.push_back(slot.name); return listed; }"))
        self.assertGreaterEqual(after.count("return listed;"), 6)
        self.assertNotRegex(after, r"return(?: \{\})?;")
        self.assertEqual(re.findall(r"listed\.custom = ([^;]*);", after), ["!stages.empty()"])
        self.assertLess(after.index("listed.custom = "), after.index("installed_set()"))

    def test_an_imported_stage_looks_like_the_folder_it_replaces(self):
        """Card thumbnails and virtual ID lookup must answer the same for imported and legacy folder names."""
        ids = code("doa4_doa2u_stage_ids.h")
        fn = body(ids, "inline std::optional<uint8_t> BaseIdForSlotName(std::string_view slot_name) {")
        conds = []
        for m in re.finditer(r"if \(([^)]*lower\.find\([^)]*\).*?)\) return (\w+);", fn):
            expr = re.sub(r'lower\.find\(("[^"]+")\) (!=|==) std::string::npos',
                          lambda x: "(%s %s name)" % (x[1], "in" if x[2] == "!=" else "not in"), m[1])
            conds.append((expr.replace("&&", "and").replace("||", "or"), m[2]))
        self.assertEqual(len(conds), 3)

        def base_of(name):
            for expr, ret in conds:
                if eval(expr, {"name": name}):
                    return ret
            return None

        text = code("doa4_doa2u_stages.cpp")
        thumb_conds = []
        for start in (m.end() for m in re.finditer(r"\b(?:if|return) \(", text)):
            end, depth = start, 1
            while depth:
                depth += {"(": 1, ")": -1}.get(text[end], 0)
                end += 1
            if "lname.find(" in text[start:end]:
                expr = re.sub(r'lname\.find\(("\w+")\) (!=|==) std::string::npos',
                              lambda m: "(%s %s name)" % (m[1], "in" if m[2] == "!=" else "not in"),
                              text[start:end - 1])
                thumb_conds.append(re.sub(r"\bhas_\w+", "True", expr.replace("&&", "and").replace("||", "or")))
        self.assertEqual(text.count("lname.find("), sum(c.count("name)") for c in thumb_conds))
        self.assertGreaterEqual(len(thumb_conds), 2)

        def answers(name):
            return (base_of(name), tuple(eval(c, {"name": name}) for c in thumb_conds))

        pairs = {"frozen_peaks": "01_frozen_peaks", "new_zack_island": "02_new_zack_island_bc", "aquarium": "03_aquarium_sea"}
        names = re.search(r"kStageNames = \{([^}]*)\};", code("doa4_doa2u_stage_names.h"))[1]
        self.assertEqual(re.findall(r'"(\w+)"', names), list(pairs))  # and this is their order in the list
        for new, old in pairs.items():
            self.assertEqual(answers(new), answers(old), new)
        self.assertEqual(len({base_of(n) for n in [*pairs, "other"]}), 4)

    def test_no_path_goes_through_the_code_page(self):
        files = sorted(os.path.basename(p) for pattern in ("doa4_doa2u_stage*", "doa4_doa2u_sfx_pause*", "doa4_doa2u_vbuf_ring*",
                                                           "doa4_sea_fish_motion*") for p in glob.glob(os.path.join(SRC, pattern)))
        self.assertGreaterEqual(len(files), 10)
        for name in files:
            self.assertNotRegex(code(name), r"[.>](generic_)?string\(\)|\bstring<char>|\bfopen|CreateFileA", name)
        self.assertGreaterEqual(code("doa4_doa2u_stages.cpp").count("doa4::Utf8("), 5)
        self.assertGreaterEqual(code("doa4_doa2u_stage_library.cpp").count("Utf8("), 4)

    def test_a_name_that_is_no_text_does_not_stop_the_start(self):
        """Utf8 throws for a name with half a surrogate pair, so a name that a folder's listing gave goes through TryUtf8."""
        for name, listed in (("doa4_doa2u_stages.cpp", 2), ("doa4_doa2u_stage_library.cpp", 1), ("doa4_doa2u_import_swap.cpp", 2)):
            text = code(name)
            self.assertEqual(text.count("TryUtf8("), listed, name)
            for start in (m.start() for m in re.finditer(r"(?<!Try)Utf8\([^;,]{0,40}\.(?:filename|extension|stem)\(\)", text)):
                # SoundFile's names are from FolderStageSet's list of sounds or from a manifest, so they are plain letters
                self.assertIn("SoundFile(", text[start - 200:start], text[start:start + 60])

    def test_no_hook_acts_without_a_stage(self):
        text = code("doa4_doa2u_stages.cpp")
        self.assertEqual(text.count("bool NoStages() { return g_slots.empty(); }"), 1)
        hooks = re.findall(r"REX_HOOK_RAW\((\w+)\) \{ (?=(.{0,200}))", text)
        self.assertEqual(len(hooks), text.count("REX_HOOK_RAW("))
        self.assertGreaterEqual(len(hooks), 29)
        clear_cam = "doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera(); "
        for name, body in hooks:
            if name in ("sub_825381A0", "sub_82538178", "sub_82522F30", "sub_823E1B30"):
                self.assertTrue(body.startswith(clear_cam), name)
                body = body[len(clear_cam):]
            self.assertTrue(body.startswith("if (doa4::doa2u_stages::NoStages()) { __imp__%s(ctx, base); return; }" % name), name)
        # what other files' hooks ask first
        self.assertIn("bool IsCustomStageActiveInAqu(const uint8_t* base) { if (NoStages()) return false;", text)
        self.assertRegex(text, r"void ApplyCustomFightCamera\([^)]*\) \{ if \(base == nullptr \|\| NoStages\(\) \|\| ")
        # the list is made and dropped at the start only
        install = slice(text.index("ListedStages Install("), text.index("void OnStageListInit("))
        change = r"g_slots\.(?!empty\(\)|size\(\))\w+|g_slots = "
        self.assertEqual(re.findall(change, text), re.findall(change, text[install]))
        self.assertEqual(re.findall(change, text), ["g_slots.push_back", "g_slots.clear"])

    def test_no_stage_is_listed_when_its_files_cannot_be_served(self):
        text = code("doa4_doa2u_stages.cpp")
        install = text[text.index("ListedStages Install("):text.index("namespace { uint32_t BuildDoa2uRowBuffer(")]
        end = install[install.index("Overlay::Build("):]
        self.assertRegex(end, r"^Overlay::Build\(orig, std::move\(replacements\), &err\); "
                              r"if \(overlay\) err = doa4::afs::InstallOverlays\([^;]*; "
                              r"if \(!overlay \|\| !err\.empty\(\)\) \{ g_slots\.clear\(\); REXLOG_WARN\([^;]*err\); return listed; \}")
        self.assertEqual(end.count("REXLOG_WARN"), 1)
        self.assertEqual(end.count("return listed;"), 2)

    def test_the_active_kind_has_its_tables(self):
        text = code("doa4_doa2u_stages.cpp")
        given = re.findall(r"g_active_stage_kind = ([^;]*);", text)
        self.assertEqual(sorted(set(given)), ["0u", "g_tables.Has(stage_kind) ? static_cast<uint8_t>(stage_kind) : uint8_t(0)"])

    def test_effects_volume(self):
        hook = code("doa4_music_mute_hooks.cpp")
        body = hook[hook.index("REX_HOOK_RAW(sub_82771650)"):]
        body = body[:body.index("__imp__sub_82771650")]
        self.assertIn("EffectsVolume(base)) doa4::doa2u_stages::SetHostSeVolume(*volume);", body)

    # ---- the stages' own sounds (src/doa4_host_sfx.h) ----

    def test_the_sounds_play_on_every_system(self):
        text = code("doa4_doa2u_stages.cpp")
        self.assertNotIn("_WIN32", text)
        self.assertNotRegex(text, r"waveOut|SDL_|mmsystem")

    def test_the_mixer_reads_every_setting(self):
        text = code("doa4_doa2u_stages.cpp")
        self.assertIn("return {.focused = !ui || !ui->HasWindow() || ui->IsFocused(), "
                      '.mute_unfocused = rex::cvar::Query<bool>("audio_mute_unfocused"), '
                      ".game_volume = g_sfx_host_vol.load(std::memory_order_relaxed), "
                      '.audio_volume = rex::cvar::Query<int32_t>("audio_volume"), '
                      '.audio_mute = rex::cvar::Query<bool>("audio_mute")};', text)

    def test_a_sound_is_logged_once_per_stage(self):
        text = code("doa4_doa2u_stages.cpp")
        self.assertRegex(text, r"if \(FirstOnThisStage\(g_sfx_logged, static_cast<uint32_t>\(id\)\)\) \{ REXLOG_INFO\([^;]*PlayCustomStageSfx\(")
        self.assertRegex(text, r"&& FirstOnThisStage\(g_breath_logged, p\)\) \{ REXLOG_INFO\([^;]*Cold breath")
        self.assertIn("static_assert(static_cast<uint32_t>(CustomSfxId::kCount) <= 32u);", text)
        load = text[text.index("void ClearDynamicParticles() {"):]    # when a stage is loaded or left
        self.assertIn("g_sfx_logged = 0u; g_breath_logged = 0u;", load[:load.index("int64_t NowMs()")])

    def test_custom_stages_lies_beside_the_program(self):
        text = code("doa4_doa2u_stages.cpp")
        self.assertIn('fs::path GetCustomStagesDir() { return rex::platform::GetExecutableFolder() / "custom_stages"; }', text)
        self.assertNotIn("current_path(", text)

    def test_the_first_sound_starts_the_mixer(self):
        text = code("doa4_doa2u_stages.cpp")
        start = r"SfxMixerThread\(\)\.Start\(SfxMixer\(\), ReadSfxSettings, NowMs\);"
        self.assertEqual(len(re.findall(start, text)), 2)
        self.assertEqual(len(re.findall(r"if \(!SfxMixer\(\)\.(?:Play|SetLoop)\([^;]*\)\) return; " + start, text)), 2)

    def test_the_sounds_end_before_the_games_audio(self):
        text, app = code("doa4_doa2u_stages.cpp"), code("dead_or_alive_4_app.h")
        self.assertEqual(text.count("HoldSfxAudio("), 2)
        install = text[text.index("ListedStages Install("):text.index("namespace { uint32_t BuildDoa2uRowBuffer(")]
        self.assertRegex(install, r"if \(!NoStages\(\)\) HoldSounds\(\); for \([^;]*; return listed; \}\s*$")
        self.assertRegex(text, r"void HoldSounds\(\) \{ const std::string why = doa4::host_sfx::HoldSfxAudio\(true\); "
                               r"if \(why\.empty\(\)\) return; SfxMixerThread\(\)\.Stop\(\); REXLOG_WARN\([^;]*why\); \}")
        self.assertIn("void StopSounds() { SfxMixerThread().Stop(); doa4::host_sfx::HoldSfxAudio(false); }", text)
        # last of the app's own work, so that a sound device that hangs costs nothing else; and after an exception
        self.assertEqual(app.count("StopSounds("), 2)
        self.assertEqual(app.count("doa4::doa2u_stages::StopSounds(); TitleApp::OnStop(); }"), 1)
        self.assertRegex(app, r"~DeadOrAlive4App\(\) override \{ [^{}]*doa4::doa2u_stages::StopSounds\(\); \}")
        stop = app[app.index("void OnStop() override {"):]      # the watchdog is declared at the top of the file as well
        self.assertLess(stop.index("doa4_arm_shutdown_watchdog();"), stop.index("StopSounds(); TitleApp::OnStop();"))


    # ---- where the stages may act (src/doa4_doa2u_stage_gate.h) and the way back to Tatami ----

    NS = "doa4::doa2u_stages::"

    # Who puts Tatami back when the gate is closed (GateOpen), and who only asks (StagesAllowedNow) as it draws or runs inside a
    # fighter's step. A new hook or function must be put in one of the lists. sub_82403200 and OnFightStageLoad are the two that
    # put Tatami back before an online match reads anything of it.
    HOOKS_RESTORE = {"sub_825381A0", "sub_82538178", "sub_82522F30", "sub_824019F8", "sub_82401A48", "sub_82401390", "sub_8245E580",
                     "sub_82580060", "sub_8255AB40", "sub_823E1B30", "sub_82403200"}
    HOOKS_ASK = {"sub_82580350", "sub_82580788", "sub_825808B8", "sub_825C9E08", "sub_824F7EE8", "sub_824FAE10", "sub_824FABF8", "sub_824F8FE8",
                 "sub_824F8F30", "sub_824F9048", "sub_82559C50", "sub_82427020", "sub_825568A0", "sub_825005F8", "sub_827830B0",
                 "sub_827835F8", "sub_82567D78", "sub_823EAF18", "sub_823F74C8", "sub_823F94F8", "sub_823F9610", "sub_82401268", "sub_82401300"}
    HOOKS_ALWAYS_RESTORE = {"sub_823EF9C0"}
    FUNCTIONS_RESTORE = {"OnStageListInit", "OnStagePageOpen", "OnFightStageLoad", "OnStagePreview", "OnSparringReset",
                         "OnOnlineRoomSelectionBegin"}
    FUNCTIONS_ASK = {"HandleStageSelectUpDown", "ResolveStageSelectConfirm", "StageSelectTitleText",
                     "StageSelectPillLabel", "StageSelectShowArrows", "IsCustomStageActive",
                     "ComputeCustomPreviewCamera", "ApplyCustomFightCamera", "PackOnlineSpectatorTrailer",
                     "IsDoa2uMatchStage"}

    # A hook asks the gate right after the NoStages() exit; closed, it runs the game's own function and nothing else.
    # The special ones do something more with the gate closed, each for the reason its comment in the source gives.
    def closed_gate(self, name):
        ns, call = self.NS, "__imp__%s(ctx, base);" % name
        tile = ("if (!%sStagesAllowedNow(base)) { if (!%sg_swap.OurStageLoaded(base, %sIsGuestRwMapped)) { %s } return; }"
                % (ns, ns, ns, call))
        slot = "if (!%sGateOpen(base) && !%sg_swap.AnySlotIsOurs(base)) { %s return; }" % (ns, ns, call)
        special = {
            "sub_824019F8": slot, "sub_82401A48": slot, "sub_82401390": slot,
            "sub_82580350": tile, "sub_82580788": tile,
            "sub_823E1B30": "if (!%sGateOpen(base)) { %sg_in_stage_select = false; %s return; }" % (ns, ns, call),
            "sub_823EF9C0": "{ using namespace %s; const uint8_t room_stage = InOnlineRoom() ? (base[kRoomMatchStageAddr] & 0x7Fu) : uint8_t(0xFFu);" % ns[:-2],
        }
        ask = "GateOpen" if name in self.HOOKS_RESTORE else "StagesAllowedNow"
        return special.get(name, "if (!%s%s(base)) { %s return; }" % (ns, ask, call)), name in special

    def hooks(self):
        text = code("doa4_doa2u_stages.cpp")
        parts = re.split(r"REX_HOOK_RAW\((\w+)\) \{ ", text)[1:]
        found = dict(zip(parts[::2], parts[1::2]))
        self.assertEqual(len(found) * 2, len(parts))
        self.assertGreaterEqual(len(found), 31)
        return found

    def test_every_hook_asks_the_gate_first(self):
        special, hooks = 0, self.hooks()
        lists = (self.HOOKS_RESTORE, self.HOOKS_ASK, self.HOOKS_ALWAYS_RESTORE)
        self.assertEqual(sorted(hooks), sorted(name for names in lists for name in names))  # each in one list
        clear_cam = "doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera(); "
        for name, body in hooks.items():
            if name in ("sub_825381A0", "sub_82538178", "sub_82522F30", "sub_823E1B30"):
                self.assertTrue(body.startswith(clear_cam), name)
                body = body[len(clear_cam):]
            idle = "if (doa4::doa2u_stages::NoStages()) { __imp__%s(ctx, base); return; } " % name
            self.assertTrue(body.startswith(idle), name)
            closed, more = self.closed_gate(name)
            special += more
            self.assertTrue(body[len(idle):].startswith(closed), name)
        self.assertEqual(special, 7)  # none of the names above has gone

    def test_every_function_for_other_hooks_asks_the_gate_first(self):
        header, text = code("doa4_doa2u_stages.h"), code("doa4_doa2u_stages.cpp")
        declared = set(re.findall(r"\b(\w+)\([^()]*(?:\(\)[^()]*)?\);", header))
        used = {}
        for path in sorted(glob.glob(os.path.join(SRC, "**", "*.cpp"), recursive=True) + glob.glob(os.path.join(SRC, "**", "*.h"), recursive=True)):
            name = os.path.relpath(path, SRC)
            if not os.path.basename(name).startswith("doa4_doa2u_stage"):
                with open(path, encoding="utf-8", errors="replace") as f:
                    raw = f.read()
                if "doa2u_stages" in raw:
                    for fn in re.findall(r"doa2u_stages::(\w+)\(", re.sub(r"//[^\n]*", "", raw)):
                        used.setdefault(fn, set()).add(name)
        # start-up and the import, pure ID proxy, restore of saved byte, volume, and end of the program
        free = {"Install", "SetStageProcess", "StageProcess", "StagesTestProcess", "LocalStageDigests",
                "SetStageThumbSprites", "SetStageTitleSprites",
                "ComputeRoomSharedStages", "BaseDoa2uStageId", "IsDoa2uMatchStageId",
                "StageSelectBannerProxy", "OnOnlineRoomSelectionEnd",
                "SetHostSeVolume", "StopSounds", "LoadStageSet", "ReadStageManifest", "StageTexturesOf",
                "SnapshotRollbackState", "ActiveTierForRollback", "RestoreRollbackHostState",
                "SyncRestoredGuestStage"}
        gated = set(used) - free
        self.assertEqual(sorted(gated), sorted([*self.FUNCTIONS_RESTORE, *self.FUNCTIONS_ASK]))
        self.assertEqual(declared - gated, {"Install", "SetStageProcess", "LocalStageDigests", "RestoreTatami",
                                            "SetStageThumbSprites", "SetStageTitleSprites",
                                            "StageSelectBannerProxy", "OnOnlineRoomSelectionEnd", "SetHostSeVolume",
                                            "StopSounds", "SnapshotRollbackState", "ActiveTierForRollback",
                                            "RestoreRollbackHostState", "SyncRestoredGuestStage"})
        self.assertRegex(text, r"void OnOnlineRoomSelectionEnd\(uint8_t\* base, uint8_t saved_raw_stage\) \{ "
                               r"if \(base == nullptr \|\| NoStages\(\) \|\| !IsDoa2uMatchStageId\(saved_raw_stage & 0x7Fu\)\) return;")
        for fn in gated:
            found = re.findall(r"(?<![:\w])%s\([^)]*\) \{ (.{0,300})" % fn, text)
            self.assertEqual(len(found), 1, fn)
            ask = r"!GateOpen\(base\)" if fn in self.FUNCTIONS_RESTORE else r"!StagesAllowedNow\(base\)"
            first = r"if \((?:base == nullptr \|\| )?NoStages\(\) \|\| (?:!g_swap\.valid \|\| )?%s(?: \|\| [^;{]*)?\) (?:\{ )?return[^;]*;" % ask
            if fn == "OnStagePreview":  # closed, skip virtual IDs and free Tatami's own preview from a slot of ours
                first = r"if \(NoStages\(\) \|\| !g_swap\.valid\) return false; if \(ctx\.r3\.u32 >= 0x100u\) return false; const uint8_t req = .*?if \(!GateOpen\(base\)\) \{ if \(IsDoa2uVirtualStageId\(req\)\) \{ g_last_preview_virtual_id = 0u; ctx\.r3\.u64 = 0u; return true; \} if \(g_swap\.AnySlotIsOurs\(base\) &&"
            elif fn == "OnStageListInit":  # closed, it must still normalize any stale virtual stage ID back to 0xFF
                first = r"if \(NoStages\(\) \|\| !g_swap\.valid\) return; if \(!GateOpen\(base\)\) \{"
            elif fn == "OnStagePageOpen":  # closed, it must still normalize any stale virtual stage ID back to 0xFF
                first = r"if \(NoStages\(\) \|\| !g_swap\.valid\) return; if \(!GateOpen\(base\)\) \{"
            elif fn == "IsCustomStageActive":
                first = r"return !NoStages\(\) && StagesAllowedNow\(base\) && \w+\(base\); \}"
            self.assertRegex(found[0], "^" + first, fn)

    def test_the_gate_is_one_place(self):
        files = sorted(os.path.basename(p) for p in glob.glob(os.path.join(SRC, "doa4_doa2u_stage*")))
        self.assertGreaterEqual(len(files), 9)
        whole = " ".join(code(name) for name in files)
        self.assertEqual(whole.count("bool InOnlineRoom() { return doa4::rpo::gate::InRoom(); }"), 1)
        gate = ("if (base == nullptr) return false; "
                "const bool in_room = InOnlineRoom(); "
                "const bool room_ok = in_room && (doa4::rpo::live::RoomHasSharedDoa2uStages() || "
                "(IsDoa2uMatchStageId(g_active_virtual_stage_id) && g_swap.valid && g_swap.OurStageLoaded(base, IsGuestRwMapped))); "
                "return StagesAllowed({.np_online = doa4::np::Online(), .rpo_in_room = in_room, "
                ".rpo_room_stages_ok = room_ok, .vanilla = doa4::vanilla::Running(), .lobby_process = g_stage_process, "
                ".guest_online_word = LoadBe32(base, kOnlineWordAddr)}); }")
        self.assertEqual(whole.count(gate), 1)
        for once in ("np::Online(", "gate::InRoom(", "vanilla::Running("):
            self.assertEqual(whole.count(once), 1, once)
        self.assertNotRegex(whole, r"np::Active|RetailOnly|getenv\(\"DOA4_(NP|RP|STAGES)")
        self.assertIn("kOnlineWordAddr = 0x8310B784u;", whole)
        self.assertEqual(re.findall(r"g_stage_process(?: = \w+|\{\w+\})", whole), ["g_stage_process{false}", "g_stage_process = stage_process"])
        install = whole[whole.index("ListedStages Install(rex::filesystem::IFileSystem& vfs, const fs::path& game_root, uint8_t* guest_base, "
                                    "const std::function<StageSet()>& installed_set) {"):]
        self.assertRegex(install, r"^[^{]*\{ if \(!g_stage_process\) return \{\}; ")

    def test_our_light_only_for_our_stage(self):
        text = code("doa4_doa2u_stages.cpp")
        light = text[text.index("void UpdateAquEnvironment(uint8_t* base) {"):text.index("uint8_t FindStageIdByCode(")]
        self.assertIn("if (StagesAllowedNow(base) && g_swap.LightIsOurs(base, IsGuestRwMapped)) { g_swap.KeepRows(base);", light)
        self.assertRegex(light, r"\} else \{ g_swap\.PutRowsBack\(base\); \} \} $")
        self.assertEqual(text.count("g_swap.KeepRows("), 1)

    def test_who_may_list_stages(self):
        app = code("dead_or_alive_4_app.h")
        self.assertEqual(app.count("doa2u_stages::Install("), 1)
        self.assertIn("SetUpStageProcess(); CompleteStageSwap(); stages_listed_ = doa4::doa2u_stages::Install(", app)
        self.assertLess(app.index("stages_listed_ = doa4::doa2u_stages::Install("),
                        app.index("doa4::rpo::live::SetLocalDoa2uStages(doa4::doa2u_stages::LocalStageDigests());"))
        self.assertLess(app.index("doa4::rpo::live::SetLocalDoa2uStages(doa4::doa2u_stages::LocalStageDigests());"),
                        app.index("doa4::rp::OnlineStart("))
        self.assertEqual(app.count("SetStageProcess("), 1)
        self.assertLess(app.index("kind_ = doa4::colour_costumes::KindOf(session_.has_value(), np_mode"), app.index("SetUpStageProcess();"))
        self.assertLess(app.index("StartNetplaySession(title);"), app.index("SetUpStageProcess();"))
        self.assertIn('void SetUpStageProcess() { const char* test_np = kStagesTestNp ? std::getenv("DOA4_STAGES_TEST_NP") : nullptr; '
                      'const bool test = doa4::doa2u_stages::StagesTestProcess(kStagesTestNp, test_np ? test_np : "", session_.has_value(), '
                      'np_mode_, std::getenv("DOA4_RP") != nullptr); if (test) REXLOG_WARN(', app)
        self.assertIn("SetStageProcess(doa4::doa2u_stages::StageProcess( kind_ == doa4::colour_costumes::ProcessKind::kLobby, "
                      "session_.has_value(), test), test);", app)
        self.assertIn("#ifdef DOA4_STAGES_TEST_NP static constexpr bool kStagesTestNp = true; #else static constexpr bool kStagesTestNp = false; #endif", app)

    def test_the_way_back_to_tatami(self):
        text, tiers = code("doa4_doa2u_stages.cpp"), code("doa4_stage_tiers_hooks.cpp")
        self.assertEqual(text.count("PutTatamiBack("), 1)
        self.assertIn("bool GateOpen(uint8_t* base) { if (StagesAllowedNow(base)) return true; RestoreTatami(base); return false; }", text)
        hooks = self.hooks()
        # where the game keeps what these places go by
        for name, address in (("kSceneStateAddr", "0x830318FBu"), ("kNextStageAddr", "0x830AD0BDu")):
            self.assertEqual(re.findall(r"\b%s = (\w+);" % name, text), [address], name)
        self.assertIn("const uint8_t scene = base[doa4::doa2u_stages::kSceneStateAddr];", hooks["sub_82403200"])
        self.assertIn("const uint8_t req = base[kNextStageAddr]; const uint8_t second = base[kNextStageAddr + 1u];", text)
        # the stage page left with a pick: only a concrete DOA2U virtual ID keeps its files
        self.assertRegex(hooks["sub_825381A0"],
                         r"const uint8_t selected = static_cast<uint8_t>\(doa4::doa2u_stages::LoadBe32\(base, doa4::doa2u_stages::kSelectedStageAddr\) & 0xFFu\); "
                         r"if \(doa4::doa2u_stages::IsDoa2uMatchStageId\(selected\)\) \{ "
                         r"doa4::doa2u_stages::ActivateVirtualStageFiles\(base, selected, false\); \} "
                         r"else \{ doa4::doa2u_stages::RestoreTatami\(base\); \} "
                         r"__imp__sub_825381A0\(ctx, base\); \}")
        # the stage page and the character page left with B, always
        clear_cam = "doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera(); "
        for name in ("sub_82538178", "sub_82522F30"):
            self.assertTrue(hooks[name].startswith(clear_cam + "if (doa4::doa2u_stages::NoStages()) { __imp__%s(ctx, base); return; } %s "
                                                   "doa4::doa2u_stages::RestoreTatami(base); __imp__%s(ctx, base); }"
                                                   % (name, self.closed_gate(name)[0], name)), name)
        # a new choice begins; a fight somewhere else; the title and the online menus; a replay vs online spectator join
        self.assertRegex(text, r"void OnStageListInit\([^)]*\) \{ [^{}]*return; .*?RestoreTatami\(base\); ")
        self.assertIn("if (req != 0xFFu && req != g_aqu_stage_id && second != g_aqu_stage_id)", text)
        self.assertIn("ShouldKeepCustomStageInLobby(", hooks["sub_82403200"])
        self.assertIn("if ((scene != s_scene && scene == 1u) || "
                      "(scene == 2u && !keep_in_lobby && (scene != s_scene || s_kept_in_lobby))) "
                      "{ doa4::doa2u_stages::RestoreTatami(base); }", hooks["sub_82403200"])
        replay = hooks["sub_823EF9C0"]
        self.assertIn("if (IsDoa2uMatchStageId(room_stage) && StagesAllowedNow(base) && ActivateVirtualStageFiles(base, room_stage, false))", replay)
        self.assertIn("base[kStageIdTableAddr + slot] = g_aqu_stage_id;", replay)
        self.assertIn("} else { RestoreTatami(base);", replay)
        self.assertLess(replay.index("RestoreTatami(base);"), replay.rindex("__imp__sub_823EF9C0(ctx, base);"))
        # Online Stage Select also runs OnStageListInit, and sub_823E8AF8 wraps virtual room stage IDs safely
        suits = code("doa4_suits_hooks.cpp")
        self.assertEqual(suits.count("doa4::doa2u_stages::OnStageListInit(ctx, base);"), 2)
        self.assertIn("const uint8_t saved_raw_stage = doa4::doa2u_stages::OnOnlineRoomSelectionBegin(base); "
                      "__imp__sub_823E8AF8(ctx, base); "
                      "doa4::doa2u_stages::OnOnlineRoomSelectionEnd(base, saved_raw_stage);", suits)
        # and the two callers, before the game's own function
        self.assertIn("REX_HOOK_RAW(sub_823E45F8) { doa4::stage_tiers::hooks::ClearStageSelectPreviewCamera(); doa4::doa2u_stages::OnFightStageLoad(base); ", tiers)
        self.assertIn("doa4::doa2u_stages::OnStagePageOpen(ctx, base); __imp__sub_825379D0(ctx, base); }", tiers)

    # Every address and size was traced to the game's code; a wrong one would overwrite something else.
    def test_where_the_game_keeps_what_is_put_back(self):
        text = code("doa4_doa2u_stage_restore.h")
        places = text[text.index("struct StagePlaces {"):]
        places = places[:places.index("};")]
        fields = dict(re.findall(r"uint32_t (\w+) = (\w+)u;", places))
        self.assertEqual(len(fields), places.count(";"))
        tables = {"files": "0x82C5D6A8", "env": "0x82C44660", "world_env": "0x82C47498", "env_size": "232", "fog": "0x82C43E68",
                  "fog_size": "40", "objects": "0x82C2A6F8"}
        slots = {"slots": "0x830ADCDC", "active_slot": "0x82FCC967", "slot_stage": "0x83035CC4", "slot_data": "0x831A64E4",
                 "slope_a": "0x831A4F03", "slope_b": "0x82FCC8E7"}
        cards = {"list_ptr": "0x8310B728", "list_count": "0x8310B72C", "list_entries": "0x8310B764", "list_shown": "0x8310B744",
                 "list_row": "0x8310B718"}
        self.assertEqual(fields, {**tables, **slots, **cards})

    # sub_823FBE18 reads the result of this hook: it must be StepSlotLoad's, and that is the game's own step's (host test)
    def test_the_loader_gives_the_games_own_result(self):
        body = self.hooks()["sub_82401390"]
        self.assertRegex(body, r"\} const uint32_t slot = ctx\.r3\.u32 & 0xFFu; ctx\.r3\.u64 = doa4::doa2u_stages::StepSlotLoad\( "
                         r"base, doa4::doa2u_stages::g_swap, slot, doa4::doa2u_stages::kNumStageIds, "
                         r"\[&\]\(uint8_t id, uint8_t priority\) \{ const PPCContext saved = ctx; ctx\.r3\.u64 = slot; ctx\.r4\.u64 = id; "
                         r"ctx\.r5\.u64 = priority; __imp__sub_82401640\(ctx, base\); ctx = saved; \}, "
                         r"\[&\] \{ __imp__sub_82401390\(ctx, base\); return ctx\.r3\.u64; \}\); \} ")

    def test_no_replay_of_our_stages(self):
        body = self.hooks()["sub_823F74C8"]
        self.assertIn("const bool ours = g_swap.OurStageLoaded(base, IsGuestRwMapped);", body)
        self.assertIn("WithoutReplayOffer(base, kReplayRuleAddr, ours, [&] { __imp__sub_823F74C8(ctx, base); });", body)
        self.assertIn("kReplayRuleAddr = 0x82FCCC3Eu;", code("doa4_doa2u_stages.cpp"))

    def test_a_disc_gives_what_the_importer_keeps(self):
        text = code("doa4_doa2u_import_disc.cpp")
        names = re.search(r"bool IsDoa2uStageAsset\(.*?kNames\[\] = \{(.*?)\};", text)[1]
        self.assertEqual(sorted(re.findall(r'"([^"]+)"', names)), sorted(kept.ENTRIES))
        self.assertEqual(len(set(kept.ENTRIES)), 13)

    def test_no_hook_is_taken_twice(self):
        ours = set(self.hooks())
        for path in glob.glob(os.path.join(SRC, "**", "*.cpp"), recursive=True):
            if os.path.basename(path) != "doa4_doa2u_stages.cpp":
                with open(path, encoding="utf-8", errors="replace") as f:
                    both = ours & set(re.findall(r"REX_HOOK(?:_RAW)?\((\w+)\)", f.read()))
                self.assertEqual(both, set(), path)

    def test_a_damaged_folder_does_not_stop_the_start(self):
        text, library = code("doa4_doa2u_stages.cpp"), code("doa4_doa2u_stage_library.cpp")
        self.assertNotIn("directory_iterator", text + library)
        self.assertEqual(text.count("ForEachEntry("), 1)
        self.assertEqual(library.count("ForEachEntry("), 1)
        self.assertRegex(text, r"const std::string unread = ForEachEntry\(custom_dir, .*? if \(!unread\.empty\(\)\) \{ REXLOG_WARN\([^;]*, unread\); \}")
        text += library
        asked = re.findall(r"(?:fs::|\.)(?:is_directory|is_regular_file|file_size|exists)\(([^;{]*?)\)", text)
        self.assertGreaterEqual(len(asked), 7)
        for args in asked:
            self.assertRegex(args, r"\bec$|_ec$")


def body(text, head):
    """From `head` to the brace that ends its block."""
    start = text.index(head)
    assert text.count(head) == 1, head
    depth = 0
    for i in range(text.index("{", start + len(head) - 1), len(text)):
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        if depth == 0:
            return text[start:i + 1]
    raise AssertionError(head)


class UpscaleWiring(unittest.TestCase):
    """The background upscaling (doa4_doa2u_upscale_job.h) in the app."""

    @classmethod
    def setUpClass(cls):
        cls.app, cls.menu = code("dead_or_alive_4_app.h"), code("doa4_menu.cpp")

    def order(self, text, *parts):
        at = -1
        for part in parts:
            self.assertEqual(text.count(part), 1, part)
            self.assertGreater(text.index(part), at, part)
            at = text.index(part)

    def test_only_a_lobby_process_makes_the_job(self):
        app = self.app
        start = body(app, "bool StartUpscaling() {")
        self.assertIn("{ if (!doa4::doa2u_import::kWindows || !guest_ready_ || !Doa2uSwapsDone() || !Doa2uLobby()) return false; ", start)
        self.assertEqual(app.count("std::make_unique<doa4::doa2u_upscale::UpscaleJob>("), 1)
        self.assertEqual(app.count("StartUpscaling()"), 2)
        self.order(start, "return false;", "make_unique<doa4::doa2u_upscale::UpscaleJob>(", "upscale_stopper_.Set(upscale_job_->Stopper());")
        for part in ("setup.exe_folder = ExeFolder();", "setup.user_data = user_data_;", "setup.game_root = SuitsGameRoot();",
                     "setup.adapter = doa4::gpu_info::AdapterText(doa4::gpu_info::Read());",
                     "setup.importer_pin = doa4::doa2u_importer::GameReleasePin();", "setup.upscaler_pin = doa4::doa2u_importer::UpscalerPin();"):
            self.assertIn(part, start)

    def test_what_may_outlive_the_app_holds_nothing_of_it(self):
        start = body(self.app, "bool StartUpscaling() {")
        self.assertIn("fx.start_job = doa4::doa2u_import::StartChildJob;", start)
        self.assertRegex(start, r"fx\.get_package = \[\]\(")
        self.assertIn("fx.log = [](", start)
        self.assertIn("fx.run_async = [this](std::function<void()> work) { doa4::doa2u_upscale::StartAfter(upscale_worker_, std::move(work)); };", start)
        self.assertEqual(self.app.count("upscale_worker_ ="), 0)
        self.assertEqual(self.app.count("fx.stop_upscaler = upscale_stopper_;"), 1)
        # the DOA3 import may get the importer that our job is just downloading
        self.assertRegex(body(self.app, "doa4::doa3_import::Flow* EnsureDoa3Flow() {"),
                         r"fx\.get_importer = doa4::doa2u_upscale::StopUpscalingFirst\( ?upscale_stopper_, \[\]\(")
        self.assertIn("fx.stop_upscaler = upscale_stopper_;", body(self.app, "doa4::doa2u_import::Flow* EnsureDoa2uFlow() {"))

    def test_what_an_import_and_the_menu_are_told(self):
        """Without the first line an import takes "upscaled" for the player's choice, without the second no update is offered in words."""
        self.order(body(self.app, "doa4::doa2u_import::Flow* EnsureDoa2uFlow() {"),
                   "fx.wants_upscaled = [this] { return UpscalingWanted(); };", "std::make_unique<doa4::doa2u_import::Flow>(std::move(fx));")
        self.assertEqual(self.app.count("wants_upscaled"), 1)
        self.order(body(self.app, "doa4::doa2u_upscale::ChoiceView StageTexturesView(bool extras, bool can_import) {"),
                   "in.update_offered = doa4::doa2u_import::UpdateOffered(doa2u_info_.section);", "return doa4::doa2u_upscale::DescribeChoice(in);")
        self.assertEqual(self.app.count("update_offered"), 1)

    def test_the_tick(self):
        tick = body(self.app, "void TickUpscaling() {")
        self.assertEqual(self.app.count("TickUpscaling();"), 1)
        self.order(body(self.app, "void UiTick() {"), "if (net_closing_.load(std::memory_order_acquire)) return;",
                   "if (doa2u_flow_) doa2u_flow_->Tick();", "if (doa3_flow_) doa3_flow_->Tick();", "TickUpscaling();")
        self.order(tick, "if (update_ended_upscaling_) {", "if (!upscale_job_ && !StartUpscaling()) return;",
                   "doa4::doa2u_upscale::UpscaleGate gate = UpscalingGate();",
                   "gate.other_copy = upscale_lock_.Held(", "upscale_job_->Want(UpscalingWanted());", "upscale_job_->Tick(clock(), gate);")
        self.assertIn('constexpr uint32_t kSceneStateAddr = 0x830AD1B2u;', code("doa4_unlocked_fps.h"))
        self.assertIn('constexpr uint32_t kReplayFlagAddr = 0x83036A30u;', code("doa4_unlocked_fps.h"))
        # the camera's byte is also set on the title and in every menu (ruling R70)
        gate = body(self.app, "doa4::doa2u_upscale::UpscaleGate UpscalingGate() {")
        for text in (tick, gate, code("doa4_doa2u_stage_choice.h"), code("doa4_doa2u_stage_choice.cpp"), code("doa4_doa2u_upscale_job.cpp")):
            self.assertNotRegex(text, r"(?i)FightPhase|82FCC952")
        for part in ("in.guest_ready = guest_ready_;",
                     "in.scene = guest_.Read(doa4::unlocked_fps::kSceneStateAddr);", "in.replay = guest_.Read(doa4::unlocked_fps::kReplayFlagAddr);",
                     "in.online_word = guest_.ReadBe32(doa4::easy_mode::kOnlineFlagAddr);", "in.in_room = doa4::rpo::gate::InRoom();",
                     "in.lobby_past_hosting = lobby_ && doa4::online_view::LobbyPastHosting(lobby_->status().state);",
                     "in.doa2u_import = Doa2uImportBusy();", "in.doa3_import = Doa3ImportBusy();"):
            self.order(gate, part, "return doa4::doa2u_upscale::GateOf(in); }")  # what is read behind it counts for nothing
        # the game's memory is not there yet on the first-run screen
        self.assertRegex(gate, r"if \(guest_ready_\) \{ in\.scene = guest_\.Read\([^;{}]*; in\.replay = guest_\.Read\([^;{}]*; "
                               r"in\.online_word = guest_\.ReadBe32\([^;{}]*; \}")
        self.assertEqual(gate.count("guest_."), 3)
        # our own child never meets a lock that the question holds
        self.assertRegex(tick, r"gate\.other_copy = upscale_lock_\.Held\( ?clock, doa4::doa2u_upscale::AskForLock\(upscale_job_->state\(\), gate\), "
                         r"\[this\] \{ return doa4::doa2u_upscale::StagesLockHeld\(user_data_\); \}\);")
        self.assertEqual(self.app.count("StagesLockHeld("), 1)
        wanted = body(self.app, "bool UpscalingWanted() const {")
        self.assertIn('StageTexturesOf(rex::cvar::Query<std::string>("doa4_doa2u_stage_textures"))', wanted)
        self.assertIn("== doa4::doa2u_stages::StageTextures::kUpscaled && UpscalingPossible();", wanted)

    def test_every_way_to_start_the_game_anew_ends_it_first(self):
        """np::restart::Relaunch and the Esc menu's own start: nothing else starts the game."""
        found = {}
        for path in glob.glob(os.path.join(SRC, "**", "*.*"), recursive=True):
            name = os.path.relpath(path, SRC).replace(os.sep, "/")
            if not name.endswith((".h", ".cpp")) or name.startswith("net/np_restart."):
                continue
            with open(path, encoding="utf-8", errors="replace") as f:
                text = re.sub(r"\s+", " ", re.sub(r"//[^\n]*", "", f.read()))
            n = text.count("restart::Relaunch(") + text.count('SetEnvironmentVariableW(L"DOA4_WAIT_PID", std::to_wstring(')
            if n:
                found[name] = n
        self.assertEqual(found, {"dead_or_alive_4_app.h": 2, "doa4_menu.cpp": 2})
        # before OnConfigure has ended: there is no job yet
        self.assertIn("restart::Relaunch(", body(self.app, "void StartAgainAfterRepair() {"))
        relaunch = body(self.app, "bool RelaunchGame(const std::filesystem::path* handoff, bool after_session, std::string* error) {")
        self.order(relaunch, "EndUpscalingForRelaunch();", "CheckConfigUnchanged();",
                   "if (doa4::np::restart::Relaunch(handoff, after_session, error)) return true; RelaunchCalledOff(); return false;")
        spawn = body(self.menu, "bool MenuDialog::StartGameAgain() {")
        self.assertIn("restart::Relaunch(", spawn)
        self.assertIn("CreateProcessW(", spawn)
        self.assertEqual(self.menu.count("StartGameAgain()"), 2)
        self.assertTrue(spawn.endswith("return true; }"))
        self.order(body(self.menu, "void MenuDialog::Restart(online_view::Control control) {"), "if (online_view::RefuseRelaunch(",
                   "if (host_.before_relaunch) host_.before_relaunch(); if (!StartGameAgain()) { "
                   "if (host_.relaunch_called_off) host_.relaunch_called_off(); return; }", "RequestShutdown(0)")
        self.assertIn("host.before_relaunch = [this] { EndUpscalingForRelaunch(); };", self.app)
        self.assertIn("host.relaunch_called_off = [this] { RelaunchCalledOff(); };", self.app)
        self.assertIn("if (upscale_job_) upscale_job_->Shutdown(kDoa2uShutdownBound);", body(self.app, "void EndUpscalingForRelaunch() {"))
        # files of an update that are in place keep it off
        self.assertIn("if (upscale_job_ && !update_ended_upscaling_) upscale_job_->Resume();", body(self.app, "void RelaunchCalledOff() {"))

    def test_an_update_ends_it_before_new_files_are_put_in_place(self):
        request = body(self.app, "doa4::updater::Request UpdateRequest(bool confirm) {")
        self.assertEqual(self.app.count("doa4::updater::Request r;"), 1)
        self.assertIn("r.may_swap = [this] { if (!OfflineForUpdate()) return false; EndUpscalingForUpdate(); return OfflineForUpdate(); };", request)
        offline = body(self.app, "bool OfflineForUpdate() const {")
        self.assertIn("if (InOnlineSession()) return false;", offline)
        self.assertIn("return !l || l->status().state == doa4::np::online::State::kOffline;", offline)
        end = body(self.app, "void EndUpscalingForUpdate() {")
        # RunThereAndWait has its host test. The job is the UI thread's, and OnStop waits for the updater's
        self.assertRegex(end, r"^void EndUpscalingForUpdate\(\) \{ doa4::doa2u_upscale::RunThereAndWait\( ?"
                         r"\[this\]\(std::function<void\(\)> fn\) \{ PostToUI\(std::move\(fn\)\); \}, "
                         r"\[this\] \{ update_ended_upscaling_ = true; if \(upscale_job_\) upscale_job_->Shutdown\(kDoa2uShutdownBound\); \}, "
                         r"\[\] \{ return doa4::updater::Cancelling\(\); \}, kDoa2uShutdownBound \+ std::chrono::milliseconds\(500\)\); \}$")
        tick = body(self.app, "void TickUpscaling() {")
        self.assertIn("{ if (update_ended_upscaling_) { if (!doa4::doa2u_upscale::UpdateCalledOff(doa4::updater::Busy(), "
                      "doa4::updater::RestartPending())) return; update_ended_upscaling_ = false; if (upscale_job_) upscale_job_->Resume(); }", tick)
        self.assertEqual(self.app.count("->Resume()"), 2)

    def test_the_end_of_the_game(self):
        stop = body(self.app, "void OnStop() override {")
        self.order(stop, "doa4_arm_shutdown_watchdog();", "if (upscale_job_) upscale_job_->Shutdown(std::chrono::milliseconds(0));",
                   "doa4::updater::Shutdown(1000);", "ui_tick_.join();", "net_closing_.store(true", "CloseSetup();", "menu_.Reset();",
                   "const auto until = std::chrono::steady_clock::now() + kDoa2uShutdownBound;", "EndUpscaling(kDoa2uShutdownBound);",
                   "EndDoa2uImport(std::max(until - std::chrono::steady_clock::now(), std::chrono::steady_clock::duration::zero()));",
                   "EndDoa3Import();", "TitleApp::OnStop();")
        end = body(self.app, "void EndUpscaling(std::chrono::milliseconds bound) {")
        self.order(end, "if (!upscale_job_) return;", "const bool ended = upscale_job_->Shutdown(bound);", "if (ended) { upscale_worker_.join();",
                   "upscale_worker_.detach();", "upscale_job_.reset();")
        self.assertIn("~DeadOrAlive4App() override { EndUpscaling(kDoa2uShutdownBound); doa4::doa2u_stages::StopSounds(); }", self.app)
        self.assertEqual(self.app.count("EndUpscaling("), 3)

    def test_nothing_waits_or_asks_because_of_it(self):
        """The upscaling ends for whatever comes. So nothing that locks a button or asks a question may know of it."""
        self.assertIn("bool Doa2uImportBusy() const { return doa2u_flow_ && doa2u_flow_->busy(); }", self.app)
        self.assertIn("bool Doa3ImportBusy() const { return doa3_flow_ && doa3_flow_->busy(); }", self.app)
        users = {m for m in re.findall(r"(\w+)\([^(){};]*\)(?: const| override)* \{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*?upscale_job_", self.app)}
        self.assertTrue(users <= {"StartUpscaling", "TickUpscaling", "EndUpscaling", "EndUpscalingForRelaunch", "RelaunchCalledOff",
                                  "EndUpscalingForUpdate", "OnStop", "StageTexturesView", "StageTextures", "SaveStageTextures", "if", "while"}, users)
        self.assertNotIn("upscale_job_", self.menu + code("doa4_setup_dialog.cpp"))
        for name in ("doa4_online_view.cpp", "doa4_updater.cpp", "doa4_doa2u_import_flow.cpp", "net/np_online.cpp"):
            self.assertNotIn("UpscaleJob", code(name), name)
        self.assertNotRegex(self.menu, r"(?i)upscal")
        self.assertRegex(self.menu, r"QuitConfirmLines\( ?SessionLocked\(\), host_\.doa2u_import && host_\.doa2u_import->busy\(\), "
                         r"host_\.suits_import && host_\.suits_import->busy\(\), host_\.doa3_import && host_\.doa3_import->busy\(\)\)")

    def test_the_choice_is_one_piece_on_both_screens(self):
        view, setup = code("doa4_doa2u_import_view.cpp"), code("doa4_setup_dialog.cpp")
        draw = body(view, "void DrawDoa2uImport(Flow& flow, const DrawHooks& hooks) {")
        self.assertEqual(view.count("DrawStageTextures("), 4)
        self.assertEqual(draw.count("DrawStageTextures(hooks.textures, hooks.enabled, hooks.defer);"), 2)
        choice = body(view, "void Choice(Flow& flow, const DrawHooks& hooks, bool choose_enabled) {")
        self.order(choice, "DrawDoa2uChosenLine(flow);", "DrawStageTextures(hooks.textures, hooks.enabled, hooks.defer);", "Notes(hooks);")
        self.assertEqual((setup + self.menu).count("RadioButton(kUpscaled") + view.count("DescribeChoice("), 0)
        self.assertIn("hooks.textures = host_.stage_textures;", body(setup, "void SetupDialog::DrawDoa2uSection() {"))
        self.assertIn("doa2u_import::DrawStageTextures(host_.stage_textures, true, GuardedDefer());", body(setup, "void SetupDialog::DrawDoa2uOffer() {"))
        self.assertIn("hooks.textures = host_.stage_textures;", body(self.menu, "void MenuDialog::DrawDoa2uImport() {"))
        self.assertEqual(self.app.count("host.stage_textures = StageTextures(false);"), 1)
        self.assertEqual(self.app.count("host.stage_textures = StageTextures(true);"), 1)
        self.assertIn("host.stage_textures = StageTextures(false);", body(self.app, "if (mode == doa4::SetupHost::Mode::kFirstRun || mode == doa4::SetupHost::Mode::kDoa2uOffer) {"))

    def test_the_choice_is_saved_at_once(self):
        save = body(self.app, "void SaveStageTextures(bool upscaled) {")
        self.order(save, 'SaveTomlKey(ConfigPath(), "doa4_doa2u_stage_textures", doa4::TomlString(value));', "if (error.empty()) {",
                   'rex::cvar::SetFlagByName("doa4_doa2u_stage_textures", value);', "if (upscale_job_) upscale_job_->Want(UpscalingWanted());")
        self.assertIn("hooks.choose = [this](bool upscaled) { SaveStageTextures(upscaled); };", self.app)
        self.assertIn('textures_save_error_.Set(error, rex::cvar::Query<std::string>("doa4_doa2u_stage_textures"));', save)
        self.assertIn("in.save_error = textures_save_error_.For(in.setting);", self.app)

    def test_the_screens_read_files_only_after_a_change(self):
        view = body(self.app, "doa4::doa2u_upscale::ChoiceView StageTexturesView(bool extras, bool can_import) {")
        self.assertRegex(view, r"if \(key != textures_read_for_ \|\| \(textures_read_\.set\.unread && "
                               r"doa4::doa2u_upscale::ReadAgain\(now - textures_read_at_, guest_ready_, UpscalingGate\(\)\)\)\) \{")
        self.order(view, "if (key != textures_read_for_ ||", "ReadNewestSet(UserData());", "doa4::doa2u_importer::Decide(")
        block = body(view, "if (key != textures_read_for_ ||")
        for slow in ("ReadNewestSet(", "doa2u_importer::Decide("):
            self.assertEqual(self.app.count(slow), block.count(slow), slow)
        self.assertIn("in.started_with = Doa2uSwapsDone() ? stages_textures_ : std::nullopt;", view)
        self.assertIn("if (!set.stages.empty()) stages_textures_ = textures;", body(self.app, "doa4::doa2u_stages::StageSet InstalledStages() {"))


if __name__ == "__main__":
    unittest.main()
