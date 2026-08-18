# ESP32-2432S028R CYD 2S LiPo Battery Tester Notes

## Goal

Build a tester for the small 2S LiPo batteries used in 1/28-scale RC racing. The eventual tester should be able to:

- Measure the resting voltage of each cell through the balance connector
- Detect cell imbalance
- Apply a controlled load and measure voltage sag
- Estimate internal resistance
- Eventually measure delivered capacity (mAh) and energy (Wh)
- Shut the load off before either cell is over-discharged

Version 1 is deliberately limited to 2S batteries. Possible future 3S or 4S support is not a version-1 requirement.

This is currently a parts and design note, not a finished wiring plan. Do not connect a LiPo directly to an ESP32 input or assemble the battery load until the complete wiring and protection scheme has been worked out.

The controller hardware is currently connected to the development Mac. That USB connection does not make the battery measurement or discharge circuit ready for use.

## Parts selected so far

See `PARTS.md` for the tracked bill of materials, ownership status, and selection requirements.

### Controller

- ESP32-2432S028R Cheap Yellow Display (CYD)

### Voltage ADC module

- Purchased Lonely Binary ADS1115 module
- Power: **3.3 V**
- SDA: **GPIO27**
- SCL: **GPIO22**
- Expected I2C address: **0x48**

The ADS1115 inputs are not 8.4 V tolerant. The midpoint and full-pack balance taps must each use a correctly sized voltage divider before reaching an ADS1115 input.

### MOSFET switch module

A dual high-power MOSFET trigger switch module has been purchased ([Amazon ASIN B0FMJH3DML](https://www.amazon.com/dp/B0FMJH3DML)). Its listing confirms:

- Load/supply voltage range includes a fully charged 2S battery (8.4 V)
- The trigger input explicitly accepts a 3.3 V signal or says it is Raspberry Pi compatible
- It has separate `TRIG/PWM` and `GND` control connections
- It is a low-side DC switch

Typical listing description:

> Dual high-power MOSFET trigger switch drive board, DC 5–36 V, 15 A continuous / 30 A peak, 0–20 kHz PWM

The advertised 15 A and 400 W figures should not be treated as realistic design targets. This project will initially use only about 1 A. The module is only an electronic switch; it does not replace the load resistor or regulate load current by itself.

Avoid generic IRF520 modules because they generally do not turn on properly from an ESP32's 3.3 V output.

### Load resistors

- Two purchased aluminum-housed wirewound resistors ([Amazon ASIN B098QMCLKW](https://www.amazon.com/dp/B098QMCLKW))
- Each resistor: **10 ohms, 25 watts, 5% tolerance**
- Screw-mount style

One resistor is the recommended initial test load:

| Pack voltage | Approximate current | Resistor heat |
| --- | ---: | ---: |
| 8.4 V (fully charged) | 0.84 A | 7.1 W |
| 7.4 V (nominal) | 0.74 A | 5.5 W |
| 6.6 V | 0.66 A | 4.4 W |

Calculations:

```text
Current = Voltage / Resistance
Power   = Voltage² / Resistance
```

The second resistor provides two later options:

- Series: 20 ohms total, approximately 0.42 A at 8.4 V
- Parallel: 5 ohms total, approximately 1.68 A at 8.4 V

Start with only one 10-ohm resistor. Do not begin with the two-resistor parallel configuration.

Even at 7 W, the resistor will become hot. Screw the aluminum case to a metal plate or heatsink for extended tests. Keep it away from the LiPo, breadboard, plastic, and wire insulation. Do not carry the load current through a solderless breadboard.

## Likely additional parts

These have not yet been selected or purchased:

- INA226 current/power sensor module with a suitable shunt
- Fuse and holder near the battery connection
- Connector matching the battery's main power connector
- Connector matching the 2S balance plug
- Voltage-divider resistors for the midpoint and full-pack ADS1115 inputs
- Temperature sensor attached to the battery
- Adequately sized hookup wire and secure terminals
- Metal mounting plate or heatsink for the load resistors

## Planned measurement arrangement

The three-wire 2S balance connector exposes:

```text
Pack negative ---- Cell 1 ---- midpoint ---- Cell 2 ---- Pack positive
```

The tester will measure:

- Cell 1 voltage from the midpoint relative to pack negative
- Total pack voltage from pack positive relative to pack negative
- Cell 2 voltage by subtraction: `pack voltage - cell 1 voltage`

Both voltages must pass through separate, correctly sized voltage dividers before reaching ADS1115 inputs. The external ADC does not remove this requirement: a fully charged pack is 8.4 V, above the permitted input range when the ADS1115 is powered from 3.3 V.

The main battery connector will supply the controlled test current through the current sensor, power resistor, and MOSFET switch.

## Desired safety behavior

The finished design should:

- Default to load **off** while the ESP32 boots or resets
- Turn the load off if either cell reaches the selected low-voltage cutoff
- Turn the load off if battery temperature or current becomes excessive
- Include a physical fuse near the battery connector
- Never use total pack voltage as the only low-voltage check
- Be tested initially at low current and under supervision on a nonflammable surface
- Permit a solderless breadboard only for low-energy measurement-circuit tests powered by a current-limited bench supply
- Never route battery discharge current through a solderless breadboard

This circuit is for discharging and testing only. Charging should always be performed with a proper LiPo balance charger.

## Next step

Record the MOSFET module's exact labels and terminal markings with clear photos. Then identify the intended pack connectors, set the version-1 current target, and create a detailed point-to-point wiring diagram. Choose the current sensor, fuse, wiring, thermal sensor, mounting hardware, and voltage-divider values as a coordinated design before attaching a battery.
