# C Coding Style Guide: Embedded Pin Function Definitions

Use this guide to generate, modify, and validate C arrays for microcontroller pin function definitions. Adhere strictly to the following formatting, layout, and naming rules.

## 1. When Arrays Apply

Emit `PinEntry`/`PinGroupEntry` tables only for sparse pin-function assignments (fixed AF mux, remap, daisy select). On platforms whose GPIO matrix routes any function to any pin (e.g. bl602, lpc82x), do NOT generate a table: the driver applies a `PIN_<PERIPH>_FUNCTION` constant to user-selected pins and derives any channel/slot arithmetically. The decision is per peripheral, not per platform: lpc82x keeps an `adcPins[]` table while its SPI/UART use the matrix.

## 2. Indentation & Spacing

- **Indentation Unit:** Use spaces only. Basic unit = 4 spaces. This is a scoped rule for pin-array initializer lists; inside function bodies and type definitions the general 2-space unit of the C coding guide applies.
- **Line Width:** Max 80 characters.
- **Nested Structure Levels:**
    - Level 1 (Elements inside the array): The opening/closing braces `{` and `}` of each structure element must be indented by exactly 4 spaces from the array declaration level.
    - Level 2 (Fields inside the element): All structure fields (e.g. `.key`, `.value`) must be indented by exactly 8 spaces.
- **Property Spacing:** The assignment sign `=` must be separated from the field name by exactly one space.
- **Horizontal Alignment:** Horizontal alignment of assignment signs (`=`) across multiple lines is strictly forbidden.

## 3. Formatting & Braces Layout

- **Array Initializer Braces:** The closing brace `}` of an array element structure and the opening brace `{` of the subsequent element MUST reside on the exact same line, separated by a comma and a space: `}, {`.
- **Preprocessor and Section-Comment Exception:** When a conditional block (`#ifdef CONFIG_...`), a standalone block comment, or an empty line separates element groups, the compressed `}, {` layout is not required at that seam: the closing brace and comma end the preceding element on its own line, and the next element opens with `{` on its own line after the seam.
- **Formatting Example:**

  ```c
  const struct Example array[] = {
      {
          .field = 1
      }, {
          .field = 2
      }
  };
  ```

## 4. Pin Grouping Constraints (PinGroupEntry)

- **Rule:** Group sequential pins into a single `PinGroupEntry` if they belong to the same Port, have strictly sequential (contiguous) Pin numbers, and share an identical Alternate Function number.
- **Multi-Group Port Splitting:** If a single physical Port contains non-contiguous blocks of pins dedicated to the same peripheral (e.g., PD0..PD1 and PD8..PD10), they MUST be split into distinct, separate `PinGroupEntry` elements.
- **Range Uniqueness:** A group's `.begin` and `.end` MUST reside on the same Port (lookup matches the range as a port × offset rectangle, so a cross-port group would match unrelated pins), and ranges sharing the same `.channel` within one array MUST NOT overlap: `pinGroupFind` returns the first channel-matching hit.
- **Isolated Pins in Group-Based Arrays:** Within an array that was chosen to be group-based, a pin that cannot join any multi-pin group MUST still be declared as a `PinGroupEntry` element with `.begin` and `.end` set to the same pin.
- **Representation Choice (Footprint, made once per array):** Estimate both forms over the whole peripheral: `PinGroupEntry` form = 6 bytes x group count, `PinEntry` form = 4 bytes x pin count, plus one sentinel entry. Choose the smaller form; on a tie choose group-based. Once chosen, the array uses that single structure type throughout — mixing `PinEntry` and `PinGroupEntry` elements in one array declaration is forbidden, because `pinFind` and `pinGroupFind` scan for exactly one layout.
- **`.value` Semantics:** A platform-defined mux descriptor consumed verbatim by `pinSetFunction()`. It is the Alternate Function number when the platform mux is a plain AF index; families may instead pack extra data into it (e.g. LPC ADC `PACK_VALUE(function, channel)`, i.MX RT `PACK_VALUE(function, daisy)`, STM32F1 `PACK_REMAP(remap, partial)`) or store the special values `PIN_DEFAULT`/`PIN_ANALOG`. For dedicated analog-port arrays (e.g., `PORT_ADC`) it is 0; on platforms whose analog pins sit on regular GPIO it carries the base ADC channel instead. Follow the driver family's existing encoding; never unpack ad hoc.
- **Peripheral Splits:** A peripheral whose pins fall into distinct function classes (e.g. address, control and data bus lines) MAY be represented by several separate arrays, one per class; each array follows the rules above independently.

## 5. Mandatory Code Commenting Rules

- **Single Pins (`PinEntry`):** The line containing the `.key` assignment MUST include an inline C-style comment stating the pin's peripheral function name (e.g., `/* ADC0_1 */`). Separate the comment from the comma by exactly one space. The text inside the comment must be padded with exactly one space on each side: `/* NAME */`.
- **Pin Groups (`PinGroupEntry`):** The line immediately preceding the `.begin` assignment MUST contain a C-style comment detailing the pin names covered by the group. A single range (`/* ADC0_0 to ADC0_7 */`), several segments (`/* ADC123_IN0 .. ADC123_IN3 and ADC12_IN4 .. ADC12_IN7 for ADC1 */`) and a signal-to-pin mapping (`/* EMC_A13:EMC_A11 are mapped to P2_0:P2_2 */`) are all legal.
- **Comment Content:** The inline comment states the peripheral function name and may carry trailing qualifiers (part variants, availability notes), e.g. `/* UART0_RXD on M48xxE8AE/M48xxGCAE */`. Entries with different `.channel` values may share identical comment text when one datasheet function serves several logical channels. Additional availability notes may occupy their own line inside the element, immediately above `.key`.
- **Dead Entries:** Disabled pin functions are omitted entirely; commented-out entries and `TODO` markers inside pin arrays are forbidden.

## 6. Strict Sorting & Termination Rules

- **Sorting Order:** First group entries into ascending-`.channel` blocks (per peripheral instance or function class). Within each block, sort strictly ascending by the compound key Port:Pin (Port:Begin-Pin for group entries), by numerical order (e.g., Port D Pin 0 comes BEFORE Port D Pin 8), not lexicographically. Compare the logical port/pin values, not the raw `PIN()` key: the packed key is 1's-complement, so ascending Port:Pin is descending raw-key order. Do not interleave instances to force one global sort.
- **Sentinel Termination:**
    - The final item of a group-based array requires `.begin = 0` and `.end = 0`.
    - The final item of a regular array requires `.key = 0`.
    - The sentinel carries the comment `/* End of pin function association list */`, inline after `.key = 0` (single-element sentinel) or after `.end = 0` (group sentinel), padded with one space on each side.

## 7. Channel Encoding for Multi-Function Pins

When entries must be distinguishable although they share a pin or a function (e.g. both `SSP0_MISO` and `SSP0_SSEL` on one pin), encode the function into `.channel` — the pin lookup matches the (pin, channel) pair — and list one entry per (pin, function) pair.

- **Rules:**
    - `CHANNEL_COUNT` = number of the peripheral's pin functions (varies, e.g. 4 for SPI, 8 for I2S; may be derived from a function-enum count).
    - Each `CHANNEL_FUNC(channel)` macro (FUNC = pin function) expands to `(channel) * CHANNEL_COUNT + N` with a unique index `N`; `CHANNEL_INDEX(channel, index)` is the generic form for iterating config pin fields in function order.
    - Repeated entries share `.key` but use function-specific `.channel`/`.value` and the full function name in the comment.
    - Both multiplicities are legal and expected: one pin with several functions (repeated `.key`, distinct `.channel`), and one function available on several candidate pins (repeated `.channel`, distinct `.key`). Every (`.key`, `.channel`) pair MUST be unique within the array; lookup (`pinFind`) returns the first match.
    - Arithmetic: `channel * CHANNEL_COUNT + N` MUST stay below 256 (uint8_t field); unpack with `% CHANNEL_COUNT` and `/ CHANNEL_COUNT` — the mask form `& (CHANNEL_COUNT - 1)` is valid only for power-of-two counts.
- **Group Arrays:** The same pairing applies to `PinGroupEntry` arrays: a range may repeat under distinct `.channel` values (e.g. AD0 vs AD1 on one synthetic `PORT_ADC`, or an EMC clock range plus its feedback variant); same-channel ranges still MUST NOT overlap (see §4).
- **Matrix Platforms:** Channel packing exists only to disambiguate shared pins; on universal-matrix platforms (see §1) neither `.channel` nor pin tables are needed — the user's pin choice is the input and the driver's routing arithmetic is the whole lookup.
- **Formatting Example:**

  ```c
  #define CHANNEL_COUNT                   4
  #define CHANNEL_INDEX(channel, index)   ((channel) * CHANNEL_COUNT + (index))
  #define CHANNEL_MISO(channel)           ((channel) * CHANNEL_COUNT + 0)
  #define CHANNEL_MOSI(channel)           ((channel) * CHANNEL_COUNT + 1)
  #define CHANNEL_SCK(channel)            ((channel) * CHANNEL_COUNT + 2)
  #define CHANNEL_SSEL(channel)           ((channel) * CHANNEL_COUNT + 3)

  ...

  {
      .key = PIN(PORT_3, 6), /* SSP0_MISO */
      .channel = CHANNEL_MISO(0),
      .value = 5
  }, {
      .key = PIN(PORT_3, 6), /* SSP0_SSEL */
      .channel = CHANNEL_SSEL(0),
      .value = 2
  }
  ```

## 8. Reference Data Layouts

```c
/**
 * @brief Representation of an isolated single pin configuration.
 * @note  Total Size: 4 bytes (Alignment: 2-byte boundary, no internal or trailing padding).
 */
struct PinEntry
{
  uint16_t key; /* 2 Bytes: Packed Port (8 bits) and Pin (8 bits) */
  uint8_t channel; /* 1 Byte: Pairing key disambiguating repeated keys (instance, function index, or class; 0 when unused) */
  uint8_t value; /* 1 Byte: Mux descriptor as consumed by pinSetFunction() (family-specific encoding) */
};

/**
 * @brief Representation of a contiguous group pin range.
 * @note  Total Size: 6 bytes (Alignment: 2-byte boundary, no internal or trailing padding).
 */
struct PinGroupEntry
{
  uint16_t begin; /* 2 Bytes: Packed starting Port:Pin configuration */
  uint16_t end; /* 2 Bytes: Packed terminating Port:Pin configuration */
  uint8_t channel; /* 1 Byte: Pairing key for repeated ranges (instance or function class; 0 when unused) */
  uint8_t value; /* 1 Byte: Identical mux descriptor for the whole range (see §4) */
};
```

`PIN()` arguments may be numeric literals (`PIN(0, 23)`) or symbolic macros (`PIN(PORT_USB, PIN_USB0_DM)`), and synthetic ports (`PORT_ADC`, `PORT_CLK`, `PORT_USB`) are legal alongside GPIO ports. Auxiliary bus-order maps (parallel raw `PinNumber` arrays for address/data buses whose logical signal order differs from pin order, e.g. EMC/FSMC) are outside the scope of this guide.

## 9. Reference Blueprint (Correct C Code Output)

The examples are simplified for layout illustration; some families pack extra data into `.value` — follow the driver family's existing encoding (see §4).

```c
/* 1. Array of sequential pin groups (compressed braces, identical mux, with group comments) */
const struct PinGroupEntry adcPinGroups[] = {
    {
        /* ADC0_0 to ADC0_7 */
        .begin = PIN(PORT_ADC, 0),
        .end = PIN(PORT_ADC, 7),
        .channel = 0,
        .value = 0
    }, {
        .begin = 0,
        .end = 0 /* End of pin function association list */
    }
};

/* 2. One-dimensional array of individual pins (sorted Port:Pin ascending, compressed braces, inline comments) */
const struct PinEntry adcPins[] = {
    {
        .key = PIN(PORT_4, 1), /* ADC0_1 */
        .channel = 0,
        .value = 0
    }, {
        .key = PIN(PORT_4, 3), /* ADC0_0 */
        .channel = 0,
        .value = 0
    }, {
        .key = PIN(PORT_7, 4), /* ADC0_4 */
        .channel = 0,
        .value = 0
    }, {
        .key = PIN(PORT_B, 6), /* ADC0_6 */
        .channel = 0,
        .value = 4
    }, {
        .key = PIN(PORT_F, 2), /* ADC1_2 */
        .channel = 1,
        .value = 4
    }, {
        .key = 0 /* End of pin function association list */
    }
};
```
