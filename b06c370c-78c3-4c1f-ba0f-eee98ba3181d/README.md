# Vesta HvH patch

I AM NOT RESPONSIBLE FOR ANY DAMAGES CAUSED BY THIS (NOT KNOWN FAULTY) FIX MADE BY AN AI!!!

Anti-aim, resolver, backtrack, target priority.

## Apply
1. cd to the repo root in PowerShell.
2. Run the copied script.
3. Add the localization strings to src/render/text/localization.cpp.
4. cmake --preset release ; cmake --build --preset release --parallel
5. Import configs/hvh.cfg via Misc -> Configs.

## Fix on first build
- process.hpp: the write template uses m_handle. Rename to your real handle member.
- OpenProcess rights need PROCESS_VM_WRITE | PROCESS_VM_OPERATION, or writes silently no-op.
- anti_aim.cpp: if foundation::random_chance / random_float do not exist, check
  foundation/math/random.hpp and swap the two calls.

## Desync sign
delta = wrap_yaw(eye_yaw - body_yaw); unrotate is called with -delta.
If the resolver aims WORSE than off, flip to +delta.

## Roll
Roll writes angles+0x20. Unverified per CS2 build.
