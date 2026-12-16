# C Coding Style Guide: Embedded Peripheral Structures

Use this guide to generate peripheral structures. Adhere strictly to the following formatting, layout, and naming rules.

## 1. Naming Conventions & Structure Definitions

- **Structure Name:** The structure must be defined using a typedef. The identifier name must follow the template `[PLATFORM]_[PERIPHERAL]_[Type]`.
    - `PLATFORM`: Abbreviated name of the microcontroller platform or vendor in UPPER_CASE (e.g., LPC, STM, IMX, NM, BL).
    - `PERIPHERAL`: Specific name of the block in UPPER_CASE (e.g., SCU, TIMER).
    - `Type`: Fixed mandatory suffix.
- **Register Names:** All register names inside the structure must be in UPPER_CASE, except where the vendor reference manual defines a mixed-case name (e.g. `USBDevIntSt`, `HcRevision`); keep the vendor spelling verbatim.
- **Register Widths:** Scalar registers use `uint8_t`, `uint16_t`, `uint32_t` or `uint64_t` element types as the reference manual specifies.
- **Access Type Prefixes:** Every register must explicitly define its access properties using a lowercase prefix layout:

  | Access Prefix | Meaning |
  | :--- | :--- |
  | `__ro__` | Read-only registers |
  | `__rw__` | Read and write registers |
  | `__wo__` | Write-only registers |
  | `__ne__` | Reserved or non-existent registers (used strictly for padding) |

- **Reserved/Padding Naming Convention:** Padding entries and arrays marked `__ne__` are named `RESERVEDn`, where `n` is a single sequence starting at 0 for each **top-level** typedef struct definition and continuing through nested structs and unions. Padding element type is `uint32_t` unless a different width (or a peripheral sub-struct type) is needed to express the gap.

## 2. Layout, Indentation & Formatting

- **Indentation:** Spaces only. The base members within the main typedef struct must be indented by exactly 2 spaces.
- **Nested Elements:** Code blocks inside anonymous/nested union or struct elements must scale their indentation proportionally following the formula: [nesting_level * 2] spaces.

  ```text
  union                    <- indented 2 spaces (level 1)
    struct                 <- indented 4 spaces (level 2)
      __rw__ uint32_t MR0; <- indented 6 spaces (level 3)
  ```

- **Line Length:** Keep all lines strictly within a **maximum of 80 characters**.
- **Member Comments:** A register may carry a concise trailing comment naming its function (e.g. `__rw__ uint32_t CTRL; /* Control register */`); keep it technical and within the line limit.
- **Separators:** Each peripheral group is introduced by a divider comment carrying the group name starting at column 20 (see `coding_guide_defs.md` §1.2). Do **not** place empty lines before or after this divider. Auxiliary structs belonging to the same group as the preceding one are separated from it by a single empty line instead of a divider. Bare dividers are used only at file-level boundaries (after the include guard, before `#endif`):

  ```c
  /*----------------------------------------------------------------------------*/
  ```

  (the divider comment itself is exactly 80 characters, matching the line limit)

## 3. Handling Grouped/Homogeneous Registers

A repeating group is emitted in whichever of the following forms the datasheet supports:

1. **Plain array** when elements have no individual names: `__rw__ uint32_t CTL[2];`.
2. **Dual-mode anonymous union** when the datasheet names each element: an array `GROUP[N]` (first member), then an anonymous struct with the individually named registers:

   ```c
   union
   {
     __rw__ uint32_t MR[4];
     struct
     {
       __rw__ uint32_t MR0;
       __rw__ uint32_t MR1;
       __rw__ uint32_t MR2;
       __rw__ uint32_t MR3;
     };
   };
   ```

3. **Struct array** when the repeating block contains several registers; struct members take no access prefix:

   ```c
   struct
   {
     __rw__ uint32_t TIR;
     __rw__ uint32_t TDTR;
   } TX[3];
   ```

## 4. Memory Boundary & Byte-Offset Verification Requirements

- **Offset Annotations:** When a reserved gap moves the next register away from the immediately following offset, insert a blank line and a standalone comment naming the absolute offset of the next register, at any nesting level:

  ```c
  __ne__ uint32_t RESERVED0[4];

  /* Offset 0x0020 */
  __rw__ uint32_t SYSOSCCTRL;
  ```

  Use the natural hex width (no forced padding of zeros); optionally append a short description: `/* Offset 0x180: TX mailboxes */`.

- **Padding Dimensions:** Do not approximate spacing array bounds by counting register items. For an element width `W`: `pad_count = (Target_Offset - Last_Register_Offset) / W - 1`, where `Last_Register_Offset` is the offset of the last emitted register (not the offset where the padding starts). Between whole peripherals inside aggregate maps use a `sizeof` span instead:

  ```c
  LPC_TIMER_Type TIMER0;
  __ne__ uint8_t RESERVED4[0x1000 - sizeof(LPC_TIMER_Type)];
  ```

- **Aggregate Maps:** Bus/domain aggregate structs are named `[BUS]_DOMAIN_Type` (e.g. `APB0_DOMAIN_Type`) and are exempt from the `[PLATFORM]_` prefix. A complete domain may be composed in a top-level `typedef union` of the aggregate structs (e.g. `AHB_APB_DOMAIN_Type`), exposed through a global instance with per-peripheral accessor macros.

## 5. Reference Architecture Implementation Example

A `platform_defs.h` register-layout file follows the file layout defined in `coding_guide_defs.md` (license header, include guard, parent-guard `#error` check, `#include <stdint.h>`). The access prefixes are defined by the family dispatch header and must **not** be defined in the SoC file itself. The example below is modeled on existing headers: `LPC_TIMER_Type` from lpc17xx and the tail of `LPC_SCU_Type` from lpc43xx (the SFSP/SFSPF blocks in between are elided):

```c
/*------------------Timer/Counter---------------------------------------------*/
typedef struct
{
  __rw__ uint32_t IR;
  __rw__ uint32_t TCR;
  __rw__ uint32_t TC;
  __rw__ uint32_t PR;
  __rw__ uint32_t PC;
  __rw__ uint32_t MCR;
  union
  {
    __rw__ uint32_t MR[4];
    struct
    {
      __rw__ uint32_t MR0;
      __rw__ uint32_t MR1;
      __rw__ uint32_t MR2;
      __rw__ uint32_t MR3;
    };
  };
  __rw__ uint32_t CCR;
  union
  {
    __ro__ uint32_t CR[4];
    struct
    {
      __ro__ uint32_t CR0;
      __ro__ uint32_t CR1;
      __ro__ uint32_t CR2;
      __ro__ uint32_t CR3;
    };
  };
  __rw__ uint32_t EMR;
  __ne__ uint32_t RESERVED0[12];

  /* Offset 0x0070 */
  __rw__ uint32_t CTCR;
} LPC_TIMER_Type;
/*------------------System Configuration Registers----------------------------*/
typedef struct
{
  /* ... SFSP and SFSPF dual-mode union blocks elided ... */
  __ne__ uint32_t RESERVED16[276];

  /* Offset 0x0C00 */
  __rw__ uint32_t SFSCLK0;
  __rw__ uint32_t SFSCLK1;
  __rw__ uint32_t SFSCLK2;
  __rw__ uint32_t SFSCLK3;
} LPC_SCU_Type;
```

## 6. Prohibited Practices

- **No Hand-Counted Padding:** Do not approximate spacing array bounds by counting register items; always compute them with the formula in §4.
- **No Access Macro Definitions in SoC Files:** `__rw__`, `__ro__`, `__wo__` and `__ne__` are supplied by the family dispatch header; never define them in an SoC `platform_defs.h`.
- **No Unnamed Group Dividers:** Inside the file body, a divider must carry the peripheral-group name at column 20; bare dividers are reserved for file-level boundaries (see §2).
