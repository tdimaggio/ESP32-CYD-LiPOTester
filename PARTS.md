# Parts List

This is the working bill of materials for version 1 of the 2S LiPo tester. Statuses distinguish parts already owned from parts that still require an engineering decision. Do not purchase safety-critical parts solely from this list until their ratings are finalized in the wiring design.

## Parts on hand

| Qty. | Part | Intended role | Status and notes |
| ---: | --- | --- | --- |
| 1 | ESP32-2432S028R Cheap Yellow Display | Controller, display, and user interface | Working; TFT_eSPI requires `ILI9341_2_DRIVER` |
| 1 | Lonely Binary ADS1115 module | Four-channel external ADC | Working at 3.3 V and I2C address `0x48`; SDA GPIO27, SCL GPIO22 |
| 1 | [Dual high-current MOSFET trigger module](https://www.amazon.com/dp/B0FMJH3DML) | Low-side electronic load switch | Listing claims 5–36 V load, 3.3–20 V control, and 0–20 kHz PWM. Terminal layout and default-off behavior must be verified before use. It is not a current regulator. |
| 2 | [10 ohm, 25 W, 5% aluminum wirewound resistors](https://www.amazon.com/dp/B098QMCLKW) | Resistive discharge load | Begin with one resistor: approximately 0.84 A and 7.1 W at 8.4 V. Chassis mounting is required for heat dissipation. |

The MOSFET module's advertised 15 A continuous, 30 A peak, and 400 W figures are not project design limits. Version 1 will initially operate near 1 A or less.

## Required before battery testing

| Qty. | Part | Selection requirements | Status |
| ---: | --- | --- | --- |
| 1 | Current/power sensor and shunt | Likely INA226-class sensor; must measure the planned discharge range accurately without routing load current through undersized PCB traces | Not selected |
| 1 | Inline fuse holder and fuses | DC-rated; placed physically close to the battery connector; final rating depends on load configuration and wire gauge | Not selected |
| 1 | Main battery connector/pigtail | Must exactly match the pack connector and safely carry the discharge current | Pack connector TBD |
| 1 | 2S balance connector/pigtail | Three-wire connector matching the pack, with clear negative/midpoint/positive identification | Pack connector TBD |
| 2 networks | Precision voltage dividers | Separate midpoint and full-pack dividers; values must keep every ADS1115 input within range at an 8.4 V pack maximum; prefer precision, low-drift resistors | Values not designed |
| 1 | Battery temperature sensor | Must attach securely to the pack and support an independent over-temperature shutdown decision | Type not selected |
| 1 | Metal mounting plate or heatsink | Sized for the aluminum load resistor with safe spacing from the battery and wiring | Not selected |
| As needed | Power wiring and secure terminals | Wire gauge, insulation, connectors, and terminal blocks rated above the fused current | Not selected |
| 1 | Default-off control network | Verify the MOSFET module's input behavior; add a gate/input pull-down if needed so reset or disconnected control cannot enable the load | Verification pending |

## Bench-development supplies

- Current-limited bench power supply for low-energy circuit validation
- Digital multimeter for confirming rails, divider outputs, current, and polarity
- Nonflammable test surface
- Insulated test leads and strain relief
- Thermal compound and mounting hardware for the load resistor

A solderless breadboard may be used only for low-energy measurement circuitry powered by the current-limited bench supply. Battery discharge current must never pass through a breadboard.

## Later or optional items

- Enclosure with ventilation and guarded hot surfaces
- Physical emergency load-disconnect switch
- Audible warning device
- Calibrated reference or precision meter for ADC calibration
- Additional load resistor switching only after the one-resistor design is validated

## Decisions needed next

1. Record clear photos and terminal markings for the MOSFET module.
2. Identify the exact main and balance connectors on the intended 2S packs.
3. Set the version-1 discharge-current target.
4. Choose the current-sensor/shunt arrangement.
5. Calculate and review both ADS1115 voltage-divider networks.
6. Select fuse rating, wire gauge, thermal sensor, and mechanical mounting as one coordinated safety design.

Do not connect a LiPo until the point-to-point wiring, divider calculations, fuse, thermal protection, per-cell cutoff, and default-load-off behavior have been reviewed together.
