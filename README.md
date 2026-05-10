# Lab2 hack_app deliverables

Artifacts:

1. `src/keygen.c` - source for the key generator.
   - Build: `gcc -O2 -Wall -Wextra src/keygen.c -o keygen -lcrypto`
   - Usage: `./keygen`, `./keygen <HWID>`, or `./keygen --install ./hack_app`

2. `src/patch_license.c` - source for the binary patcher.
   - Build: `gcc -O2 -Wall -Wextra src/patch_license.c -o patch_license`
   - Usage: `./patch_license ./hack_app ./hack_app_patched`

3. `hack_app_patched` - patched binary generated from the provided `hack_app`.

4. `report.pdf` - reverse engineering report with screenshots.
