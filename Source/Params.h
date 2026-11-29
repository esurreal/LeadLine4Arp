#pragma once
// Parameter table for Leadline (Nord Lead-style arp synth).
// X(id, name, group, kind, min, max, default, skew, choices)
//   kind 0 = float, 1 = choice ("A|B|C", default = index), 2 = integer

namespace rev {

#define LEAD_RATES  "1/4|1/8D|1/8|1/8T|1/16D|1/16|1/16T|1/32"
#define LEAD_LFODIV "4 Bars|2 Bars|1 Bar|1/2|1/4|1/8|1/16|1/4T|1/8T|1/4D|1/8D"
#define LEAD_DLYDIV "1/2|1/4D|1/4|1/8D|1/8|1/8T|1/16D|1/16"

#define LEAD_ARPMODES "Up|Down|Up/Down|Down/Up|Random|As Played|Chord|Converge|Diverge"
#define LEAD_PATTERNS "Straight|Accent|Pulse|Gallop|Tresillo|Syncopated|Roll|Sparse"

// 9 parameters per lane, always in this order (the engine indexes them by offset).
#define LEAD_ARP_LANE(X, n, grp, on, mode, rate, oct, gate, swing, pat, trans, lvl) \
  X(arp##n##On,    "On",        grp, 1, 0, 0, on,   1, "Off|On") \
  X(arp##n##Mode,  "Mode",      grp, 1, 0, 0, mode, 1, LEAD_ARPMODES) \
  X(arp##n##Rate,  "Rate",      grp, 1, 0, 0, rate, 1, LEAD_RATES) \
  X(arp##n##Oct,   "Octaves",   grp, 2, 1, 4, oct,  1, "") \
  X(arp##n##Gate,  "Gate",      grp, 0, 0.1, 1, gate, 1, "") \
  X(arp##n##Swing, "Swing",     grp, 0, 0, 0.6, swing, 1, "") \
  X(arp##n##Pat,   "Pattern",   grp, 1, 0, 0, pat,  1, LEAD_PATTERNS) \
  X(arp##n##Trans, "Transpose", grp, 2, -24, 24, trans, 1, "") \
  X(arp##n##Level, "Level",     grp, 0, 0, 1, lvl,  1, "")

#define REV_PARAMS(X) \
  /* Arp master */ \
  X(arpOn,   "Arp",  "Arp Master", 1, 0, 0, 1, 1, "Off|On") \
  X(arpHold, "Hold", "Arp Master", 1, 0, 0, 0, 1, "Off|Latch|Toggle") \
  /* Four independent arpeggiator lanes (on, mode, rate, octaves, gate, swing, pattern, transpose, level) */ \
  LEAD_ARP_LANE(X, 1, "Arp 1", 1, 0, 5, 2, 0.55, 0.0, 0, 0,   1.0) \
  LEAD_ARP_LANE(X, 2, "Arp 2", 1, 6, 0, 1, 0.35, 0.0, 0, -12, 0.6) \
  LEAD_ARP_LANE(X, 3, "Arp 3", 0, 1, 3, 1, 0.5,  0.0, 3, 12,  0.7) \
  LEAD_ARP_LANE(X, 4, "Arp 4", 0, 4, 7, 2, 0.4,  0.0, 6, 0,   0.7) \
  /* Oscillator 1 */ \
  X(o1Wave, "Wave",        "Oscillator 1", 1, 0, 0, 0, 1, "Saw|Pulse|Triangle|Sine") \
  X(o1Pw,   "Pulse Width", "Oscillator 1", 0, 0.05, 0.95, 0.5, 1, "") \
  X(o1Semi, "Semitones",   "Oscillator 1", 2, -24, 24, 0, 1, "") \
  X(o1Fine, "Fine",        "Oscillator 1", 0, -50, 50, 0, 1, "") \
  /* Oscillator 2 */ \
  X(o2Wave, "Wave",        "Oscillator 2", 1, 0, 0, 0, 1, "Saw|Pulse|Triangle|Sine|Noise") \
  X(o2Pw,   "Pulse Width", "Oscillator 2", 0, 0.05, 0.95, 0.5, 1, "") \
  X(o2Semi, "Semitones",   "Oscillator 2", 2, -24, 24, 0, 1, "") \
  X(o2Fine, "Fine",        "Oscillator 2", 0, -50, 50, 7, 1, "") \
  X(o2Mod,  "Osc Mod",     "Oscillator 2", 1, 0, 0, 0, 1, "Off|Sync|FM") \
  X(o2Fm,   "FM Amount",   "Oscillator 2", 0, 0, 1, 0.3, 1, "") \
  /* Oscillator stack: detuned copies of the oscillator pair, spread across the stereo field */ \
  X(stackN,      "Layers",  "Osc Stack", 2, 1, 7, 3, 1, "") \
  X(stackDetune, "Detune",  "Osc Stack", 0, 0, 1, 0.3, 1, "") \
  X(stackSpread, "Stereo",  "Osc Stack", 0, 0, 1, 0.6, 1, "") \
  /* Mixer */ \
  X(o1Level,  "Osc 1", "Mixer", 0, 0, 1, 0.8, 1, "") \
  X(o2Level,  "Osc 2", "Mixer", 0, 0, 1, 0.6, 1, "") \
  X(subLevel, "Sub",   "Mixer", 0, 0, 1, 0.25, 1, "") \
  X(slop,     "Slop",  "Mixer", 0, 0, 1, 0.25, 1, "") \
  /* Filter */ \
  X(fMode,    "Type",      "Filter", 1, 0, 0, 0, 1, "LP 24|LP 12|Band|High|Notch") \
  X(cutoff,   "Cutoff",    "Filter", 0, 20, 20000, 1800, 0.3, "") \
  X(res,      "Resonance", "Filter", 0, 0, 1, 0.25, 1, "") \
  X(drive,    "Drive",     "Filter", 0, 0, 1, 0.15, 1, "") \
  X(keyTrack, "Key Track", "Filter", 0, 0, 1, 0.5, 1, "") \
  /* Mod envelope */ \
  X(mA, "Attack",  "Mod Envelope", 0, 0.001, 10, 0.003, 0.3, "") \
  X(mD, "Decay",   "Mod Envelope", 0, 0.001, 10, 0.35, 0.3, "") \
  X(mS, "Sustain", "Mod Envelope", 0, 0, 1, 0.2, 1, "") \
  X(mR, "Release", "Mod Envelope", 0, 0.005, 10, 0.3, 0.3, "") \
  X(menvFilter, "Filter",       "Mod Env Amount", 0, -1, 1, 0.5, 1, "") \
  X(menvPitch,  "Osc 2 Pitch",  "Mod Env Amount", 0, -1, 1, 0, 1, "") \
  X(menvPw,     "Pulse Width",  "Mod Env Amount", 0, -1, 1, 0, 1, "") \
  X(menvFm,     "FM",           "Mod Env Amount", 0, -1, 1, 0, 1, "") \
  /* Amp envelope */ \
  X(aA, "Attack",  "Amp Envelope", 0, 0.001, 10, 0.003, 0.3, "") \
  X(aD, "Decay",   "Amp Envelope", 0, 0.001, 10, 0.25, 0.3, "") \
  X(aS, "Sustain", "Amp Envelope", 0, 0, 1, 0.7, 1, "") \
  X(aR, "Release", "Amp Envelope", 0, 0.005, 10, 0.2, 0.3, "") \
  /* LFO */ \
  X(lfoWave,   "Shape",  "LFO", 1, 0, 0, 0, 1, "Sine|Triangle|Saw|Square|Random") \
  X(lfoRate,   "Rate",   "LFO", 0, 0.02, 50, 4, 0.3, "") \
  X(lfoSync,   "Sync",   "LFO", 1, 0, 0, 0, 1, "Off|On") \
  X(lfoDiv,    "Division", "LFO", 1, 0, 0, 4, 1, LEAD_LFODIV) \
  X(lfoPitch,  "To Pitch",  "LFO", 0, 0, 1, 0, 1, "") \
  X(lfoFilter, "To Filter", "LFO", 0, 0, 1, 0, 1, "") \
  X(lfoPw,     "To PW",     "LFO", 0, 0, 1, 0, 1, "") \
  X(lfoFm,     "To FM",     "LFO", 0, 0, 1, 0, 1, "") \
  X(lfoAmp,    "To Amp",    "LFO", 0, 0, 1, 0, 1, "") \
  /* Voice */ \
  X(voiceMode, "Mode",         "Voice", 1, 0, 0, 0, 1, "Poly|Mono|Unison") \
  X(uniVoices, "Uni Voices",   "Voice", 2, 2, 8, 3, 1, "") \
  X(uniDetune, "Uni Detune",   "Voice", 0, 0, 1, 0.25, 1, "") \
  X(glide,     "Glide",        "Voice", 0, 0, 3, 0, 0.4, "") \
  X(bendRange, "Bend Range",   "Voice", 2, 0, 24, 2, 1, "") \
  X(wheelVib,  "Wheel Vibrato","Voice", 0, 0, 1, 0.3, 1, "") \
  X(wheelCut,  "Wheel Filter", "Voice", 0, 0, 1, 0.4, 1, "") \
  X(volume,    "Volume",       "Voice", 0, 0, 1, 0.7, 1, "") \
  /* Effects */ \
  X(chMix,   "Mix",   "Chorus", 0, 0, 1, 0.3, 1, "") \
  X(chRate,  "Rate",  "Chorus", 0, 0.1, 5, 0.6, 0.5, "") \
  X(chDepth, "Depth", "Chorus", 0, 0, 1, 0.5, 1, "") \
  X(dlMix,  "Mix",      "Delay", 0, 0, 1, 0.2, 1, "") \
  X(dlSync, "Sync",     "Delay", 1, 0, 0, 1, 1, "Off|On") \
  X(dlDiv,  "Division", "Delay", 1, 0, 0, 3, 1, LEAD_DLYDIV) \
  X(dlTime, "Time",     "Delay", 0, 0.02, 1.5, 0.35, 0.5, "") \
  X(dlFb,   "Feedback", "Delay", 0, 0, 0.95, 0.35, 1, "") \
  X(rvMix,  "Mix",  "Reverb", 0, 0, 1, 0.12, 1, "") \
  X(rvSize, "Size", "Reverb", 0, 0, 1, 0.55, 1, "") \
  X(rvDamp, "Damp", "Reverb", 0, 0, 1, 0.5, 1, "")

#define REV_X_ENUM(id, ...) id,
enum ParamId { REV_PARAMS(REV_X_ENUM) numParams };
#undef REV_X_ENUM

struct ParamDef {
  const char* id; const char* name; const char* group;
  int kind; float mn, mx, def, skew; const char* choices;
};

#define REV_X_DEF(id, name, grp, kind, mn, mx, df, sk, ch) \
  { #id, name, grp, kind, (float)(mn), (float)(mx), (float)(df), (float)(sk), ch },
inline const ParamDef* paramTable() {
  static const ParamDef t[] = { REV_PARAMS(REV_X_DEF) };
  return t;
}
#undef REV_X_DEF

} // namespace rev
