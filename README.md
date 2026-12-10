# 3-Stage Floating-Point-Free Diffusion Engine (32 / 64 / 128 / 256 Bits)
> *"Es tan simple que no puedes imaginarlo."* / *"It is so simple you cannot imagine it."*

**Author:** LuCy  
**License:** Public Domain (CC0 1.0 Universal / The Unlicense) — See `LICENSE.txt` & `LICENSE_EN.txt`.  
**Release Policy:** This repository is a **public domain release archive**. The author (**LuCy**) delivers this work free of charge for the good of all and **does not provide technical support, maintenance, or consulting**. The community is free to use, explain, port, and maintain derivatives.

---

## 1. Engineering Facts (No Theory — Executable & Synthesizable)
Conceived originally in discrete logic (1998) and scaled for modern platforms, this architecture proves that **maximum statistical diffusion, instant avalanche, and bit-exact determinism** require zero floating-point arithmetic (`IEEE 754`):

* **Zero Floating-Point:** Uses strictly integer modular multiplication (`Shift-and-Add + Carry`) and bitwise `XOR`. Bit-exact determinism across every platform.
* **Zero-Cycle Topological Shifts:** Bit offsets (`17, 11, 15, 14` scaled by $S = N/32$) are wired directly as bus taps.
* **3-Stage Pipeline:** Pre-mix (`>> 17*S`) $\rightarrow$ Stage 1 (`* K1`, `>> 11*S`) $\rightarrow$ Stage 2 (`* K2`, `>> 15*S`) $\rightarrow$ Stage 3 (`* K3`, `>> 14*S`) + optional synchronous `Retro-Loop`.

---

## 2. Bus & Dataflow Diagram (ASCII)

```text
   ====[ N ]====>  Full Parallel Bus (N = 32 / 64 / 128 / 256 bits)
   ----[N-k]---->  Topological Shifted Tap (0 cycles)
   ----( 1 )---->  1-Bit Carry / Control Line

   [ STATE REGISTER X ] ====[ N ]====> (+) ---> [ X0 = X ^ (X >> 17*S) ]
                                                    |====[ N ]====>
   =====================================================================
   STAGE 1:  M1 = X0 * K1 (Shift-Add + Carry)  ---> [ X1 = M1 ^ (M1 >> 11*S) ]
   STAGE 2:  M2 = X1 * K2 (Shift-Add + Carry)  ---> [ X2 = M2 ^ (M2 >> 15*S) ]
   STAGE 3:  M3 = X2 * K3 (Shift-Add + Carry)  ---> [ X3 = M3 ^ (M3 >> 14*S) ]
   =====================================================================
                                                    |====[ N ]====> [ OUT / RETRO-LOOP ]
```

## Physical Pinout Reference — Stage ALU (`GAL22V10` DIP-24)

Matches the exact pin assignment in `ETAPA_ALU.PLD` for discrete 4-bit nibble cascading:
```text
                 +------\_/------+
     Data Bit 0  | 1          24 | VCC (+5V / +3.3V)
     Data Bit 1  | 2          23 | NC
     Data Bit 2  | 3          22 | NC
     Data Bit 3  | 4          21 | NC
      Tap Bit 0  | 5          20 | NC
      Tap Bit 1  | 6  GAL     19 | NC
      Tap Bit 2  | 7  22V10   18 | COUT (Propagated Carry Out)
      Tap Bit 3  | 8          17 | Q3   (Stage Output Bit 3)
  CIN (Carry In) | 9          16 | Q2   (Stage Output Bit 2)
             NC  | 10         15 | Q1   (Stage Output Bit 1)
             NC  | 11         14 | Q0   (Stage Output Bit 0)
            GND  | 12         13 | NC
                 +---------------+
```
* **Archival Record (CERN / Zenodo):**
  * **Version `v1.0` DOI:** https://doi.org/10.5281/zenodo.25030823 (December 10, 2026)
  * **Concept DOI (All Versions):**  https://doi.org/10.5281/zenodo.25030822
  * **Software Heritage SWHID:** `swh:1:dir:845af375febb4b0f3976689dcb6b56d4981f1a50`
---

## 3. Modern Hardware Replacements & Real Physical Limitations
When porting the original 1998 discrete topology (`3x GAL22V10 UHS` + `4x 74AC164`) to modern components, each implementation path carries specific physical trade-offs:

| Target Technology | Modern Devices | Main Advantage | Real Physical Limitations & Constraints |
| :--- | :--- | :--- | :--- |
| **Discrete SOIC Logic** | `74AUC164` / `74LVC164A` + `74AUC283` + `74AUC86` | Preserves exact external shift-register topology with parallel taps. | Operates at **1.8V–2.5V** with **< 600 ps** edge rates. Requires a 4-layer PCB, solid ground plane, series damping resistors (33 Ω / 49.9 Ω), and length-matched clock trees (`H-Tree`) to prevent ringing and false triggers. |
| **Classic PLD (Pin-Compatible)** | `ATF22V10C-5` / `ATF1502AS` (`ETAPA_ALU.PLD`) | Drop-in compatibility with WinCUPL equations and deterministic fixed routing delays. | Fixed **~5 ns** propagation delay per pass and limited to **10 macrocells** per 22V10 chip; scaling to 256 bits requires cascading multiple CPLDs. |
| **Modern Low-Cost FPGA** | Lattice `iCE40`, AMD `Artix-7`, Gowin `Tang Nano` (`motor_3etapas.v`) | Integrates all **256 bits in parallel** inside a single chip with zero external pin capacitance. | Internal Place & Route delays vary per synthesis run; requires synchronous registers between stages rather than purely asynchronous feedback loops. |
| **CPU / Microcontroller** | Any ARM, RISC-V, x86 (`motor_3etapas.c`) | Zero extra hardware; reproduces exact bit-level test vectors anywhere. | Executes the 3 stages sequentially on the CPU ALU rather than in true single-clock hardware parallelism. |

---

## 4. Instant Verification Commands
1. **Verify C Implementation (GCC / Clang):**
   ```bash
   gcc -O3 -march=native motor_3etapas.c -o motor && ./motor
   ```
2. **Verify Verilog Hardware RTL (Icarus Verilog):**
   ```bash
   iverilog -o sim motor_3etapas.v tb_motor_3etapas.v && vvp sim
   ```
3. **Verify Exact Hexadecimal Vectors:** Compare against `TEST_VECTORS.txt`.

---

*Freely shared by **LuCy**, from the deserts of sand to the entire community, with the wish that it serves to build and do good.*
