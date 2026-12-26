// nu2api/nupostfiltergen.cpp: placed by tools/new.py; file name from saga-pc.

// saga-pc's NuPostFilterGen (same engine tree): a vtable pointer, then the
// bool `enabled` at offset 4. LIJ1's own layout beyond this function still
// needs evidence of its own.
class NuPostFilterGen {
  public:
    virtual ~NuPostFilterGen() {
    }

    virtual void reset();
    bool enabled;
};

// FUNCTION: LEGOINDY 0x006bb2c0
void NuPostFilterGen::reset() {
    enabled = false;
}
