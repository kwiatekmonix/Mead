// Mead - a drum room for sampled drums, by Ml Dean.
//
// Virtual resampling, no impulse responses: an optional old-sampler stage, three
// virtual speakers (low / mid / high) plus a dedicated kick speaker and mic,
// close, overhead and room microphones, a modelled room (early reflections and
// a feedback-delay tail) and a parallel Blend with the clean input.
// The engine (mead_dsp.h) was prototyped as a Reaper JSFX.
// Parameter 0 (Level) is harmless: the MPC nudges it on every load.

#include "mpc_plugin.h"
#include "mead_dsp.h"

namespace {

// host order: name, id, range, default, unit, decimals, engine index
struct Def { const char* id; const char* name; float lo, hi, def; const char* unit; int dec; int engine; };
constexpr int kChoice = -1;
const Def kDefs[] = {
#include "mead_table.inc"
};
constexpr int kCount = (int)(sizeof(kDefs) / sizeof(kDefs[0]));
constexpr int kListenCount = 6;

} // namespace

class Mead : public mpc::Plugin
{
public:
    Mead() : mpc::Plugin(makeInfo())
    {
        for (const Def& d : kDefs)
        {
            if (d.dec == kChoice)
            {
                std::vector<std::string> c;
                if (d.engine == p_mode) c = {"Live", "Standard", "Mix"};
                else if (d.engine == p_room) c = {"Closet", "Studio", "Cellar", "Hall"};
                else c = {"Punch", "Flat", "Condenser"};
                addParam(mpc::choiceParam(d.id, d.name, c, (int)d.def));
            }
            else
                addParam(mpc::floatParam(d.id, d.name, d.lo, d.hi, d.def, d.unit, d.dec));
        }
        const char* ids[kListenCount] = {"l_kick", "l_low", "l_mid", "l_high", "l_oh", "l_room"};
        const char* names[kListenCount] = {"Solo Kick", "Solo Low", "Solo Mid", "Solo High", "Solo OH", "Solo Mics"};
        for (int i = 0; i < kListenCount; ++i) addParam(mpc::boolParam(ids[i], names[i], false));
        addPrograms();
    }

    void prepare(double sampleRate, int) override { rate_ = sampleRate; reset(); }

    void reset() override
    {
        pull();
        engine_.reset(rate_);
    }

    void process(mpc::ProcessContext& ctx) override
    {
        mpc::ScopedDenormalsOff noDenormals;
        if (ctx.numOutputs < 1 || !ctx.inputs || ctx.numInputs < 1) return;
        if (pull()) engine_.update();
        const float* inL = ctx.inputs[0];
        const float* inR = ctx.numInputs > 1 ? ctx.inputs[1] : inL;
        float* outL = ctx.outputs[0];
        float right[256];
        for (int at = 0; at < ctx.numFrames; at += 256)
        {
            const int n = ctx.numFrames - at < 256 ? ctx.numFrames - at : 256;
            engine_.process(inL + at, inR + at, outL + at, ctx.numOutputs > 1 ? ctx.outputs[1] + at : right, n);
        }
    }

private:
    // copies the parameters into the engine; true if anything changed
    bool pull()
    {
        bool changed = false;
        for (int i = 0; i < kCount; ++i)
        {
            const float v = get(i);
            float& t = engine_.p[kDefs[i].engine];
            if (t != v) { t = v; changed = true; }
        }
        unsigned mask = 0;
        for (int i = 0; i < kListenCount; ++i)
            if (get(kCount + i) >= 0.5f) mask |= 1u << (2 + i);
        if (mask != engine_.listen) { engine_.listen = mask; changed = true; }
        return changed;
    }

    // built-in programs: her "Banquet Hall" settings, then the same kit in the other rooms
    void addPrograms()
    {
        const struct { const char* name; int room; } list[] = {{"Banquet Hall", 3}, {"Studio", 1}, {"Cellar", 2}, {"Closet", 0}};
        for (const auto& pr : list)
        {
            std::vector<float> values;
            for (const Def& d : kDefs) values.push_back(d.engine == p_room ? (float)pr.room : d.def);
            for (int i = 0; i < kListenCount; ++i) values.push_back(0.0f);
            addProgram(pr.name, values);
        }
    }

    static mpc::PluginInfo makeInfo()
    {
        mpc::PluginInfo info;
        info.name         = "Mead";
        info.vendor       = "Ml Dean";
        info.uniqueId     = MPC_FOURCC('M', 'I', 'M', 'D');
        info.version      = 1000;
        info.isInstrument = false;
        info.numInputs    = 2;
        info.numOutputs   = 2;
        info.tailSamples  = 132300;
        return info;
    }

    double rate_ = 44100.0;
    mead::Engine engine_;
};

MPC_PLUGIN_ENTRY(Mead)
