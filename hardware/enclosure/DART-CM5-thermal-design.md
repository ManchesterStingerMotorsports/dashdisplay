# DART CM5 passive cooling

**Prototype design for fit and thermal testing.** Machine the contact boss as part of the finned aluminium lid. A reusable pad stays on the boss and releases from the CM5 when the lid is lifted. The tray and lid mating surfaces set the closed height. Support the CM5 at its four mounting holes with standoffs matched to the 1.5 mm connector stack.

## Assembly geometry

All dimensions are in millimetres in the DART assembly coordinate system. The main DART assembly uses the original lid height. The VCU sits on the tray. Four 12.155 mm PA12 spacers support the logger above it. The 1.5 mm CM5 stack uses two Amphenol 10164227-1001A1RLF sockets.

| Surface | Z |
|---|---:|
| Finned lid, inside plane | −1.800 |
| Boss contact face | −2.415 |
| CM5 processor heat spreader | −3.5458 |
| Datalogger front surface, nominal | −8.570 |
| Datalogger back surface | −10.170 |
| VCU front surface, nominal | −22.325 |
| VCU back and tray mounting faces | −23.925 |

The lid has 6.770 mm of nominal clearance above the datalogger. The processor face rises 5.0242 mm above the nominal front surface in the assembly model. The bare gap is 1.7458 mm, leaving **1.1308 mm** for the pad under the 0.615 mm boss. The modelled interface has nominal face contact. Measure the assembled gap before specifying the final machining tolerance. [CM5 mechanical dimensions](https://datasheets.raspberrypi.com/cm5/cm5-datasheet.pdf#page=17)

The four mounting centres match the transform **X = PCB X − 56.5, Y = 30.2 − PCB Y**. The heat spreader centre is (116.025, 62.0125) on the PCB and **(59.525, −31.8125)** in the enclosure. Its modelled top face measures 10.58 × 17.00 mm. The long axis runs along Y.

| Reference model | Profile X × Y | Corner radius | Height |
|---|---:|---:|---:|
| [Boss](DART%20-%20CM5%20thermal%20boss%20reference.step) | 10 × 16 | 1.5 | 0.615 |
| [Pad in the closed assembly](DART%20-%20CM5%20thermal%20pad%20installed.step) | 9 × 15 | 1.0 | 1.1308 |

Import both STEP bodies at the assembly origin with no rotation or translation. They are separate references for checking fit. The boss represents material to retain when machining the lid from stock. The pad model represents its compressed height and omits lateral bulging. Both solids were checked after STEP reimport for valid geometry, nominal face contact and zero overlapping volume.

## Interface and tolerances

Specify **Parker Chomerics THERM-A-GAP PAD 30RBU**, 0.060 in (1.524 mm) free thickness, die-cut to the pad profile above. The U suffix specifies a non-tacky face. Place that face against the processor and the tacky face against the boss. Request a sample and compression-force data for this thickness and area. The published values are typical. [Parker CHODS1198, pp. 1–3](https://www.parker.com/content/dam/Parker-com/Literature/Chomerics/datasheets/Parker-Chomerics-THERM-A-GAP-PAD-30RB-Datasheet-CHODS1198.pdf)

The nominal compression is **25.8%**. Parker lists ±10% thickness tolerance and a typical 5–40% deflection range. At the nominal installed gap, thickness tolerance alone gives 17.6–32.5% compression. Across the full pad thickness tolerance, the corresponding installed gap window is **1.006–1.303 mm**. Use **1.1308 ± 0.10 mm** as the prototype target for the entire assembly. This gives about 10–39% compression across the specified pad thickness range.

Measure the bare spreader-to-lid gap at all four corners with the carrier and CM5 secured. Subtract 1.1308 mm from the measured gap to set the boss projection. Include the lid, tray, PCB, standoff and module variations in the gap budget. Check that the pad stays within the spreader footprint at the limits of lateral placement. If the measured gap spread exceeds the target, adjust the projection or pad thickness and repeat the fit check.

The 134 mm² contact area converts each 10 kPa of pad pressure into 1.34 N of normal load. Obtain the actual pressure at the worst compression from the supplier and confirm it against the module mounting limits. Check board and module deflection at the four CM5 supports. The carrier uses the zero-component-clearance underside of the 1.5 mm stack. The lid must seat on its mating surfaces without forcing the carrier or module to bend.

## Flex and mating checks

J13 and J5 are both Würth 68611214422 bottom-contact sockets. Their mouths face the same direction and the PCBs face each other. The untwisted U-bend reverses the pin order, so J13 pin 1 reaches J5 pin 12. Specify a **Type 1 FFC with contacts on the same face**. Check the conductor face and pin order against the cable drawing before installation. The STEP model represents the cable envelope. [Würth connector](https://www.we-online.com/components/products/datasheet/68611214422.pdf) · [Würth FFC types](https://www.we-online.com/en/components/products/WR-FFC_FLAT_FLEXIBLE_CABLE_1_00_MM)

The stock **Würth 686612050001** cable is 50 ±3 mm long, with 10 ±2 mm support tape at both ends. J13 remains at (84, 73) mm on the logger. J5 is at (92, 73) mm on the VCU. The 8 mm offset shortens the logger-side straight section and pulls the bend away from J11. [Würth cable drawing](https://www.we-online.com/components/products/datasheet/686612050001.pdf)

| Cable length | Straight length at J13 | J11 clearance | Minimum component clearance |
|---|---:|---:|---:|
| 47 mm | 12.89 mm | 3.26 mm | 0.34 mm |
| 50 mm | 14.89 mm | 1.89 mm | 0.35 mm |
| 53 mm | 16.39 mm | 0.55 mm | 0.34 mm |

The model uses a 9.0514 mm centreline separation, 3.90 mm insertion at each end and a semicircular bend. At the shortest cable length the straight section extends 0.89 mm beyond a 12 mm stiffener. The nominal web is 0.121 mm thick. The endpoints use 0.151 mm web and 0.34 mm end thickness. D17 and D19 set the minimum gap at the edge of the flex. The model uses the nominal 13 mm width and nominal board positions. Check actual seating, insulation clearance and vibration with the assembled hardware.

The main assembly includes the sidewall, VCU and datalogger. The repaired Würth connector models at J5, J6, J9 and J13 on the sidewall use simplified central contact profiles. Rigid mating contacts overlap in the CAD check. Verify physical engagement and insertion force.

## Verification

1. Confirm that the pad contacts the full intended area with the lid seated. Check that the lid lifts vertically and the pad stays attached after repeated service cycles. Inspect pad damage, compression recovery and alignment.
2. Run the longest expected logging session at the maximum expected ambient temperature with the enclosure closed, the car stationary, telemetry active and sustained SSD writes. Record CPU temperature, throttling, SSD temperature and dropped samples. Compare runs with and without thermal contact under the same conditions.
3. Target a CPU temperature below 75 °C, with no thermal throttling or dropped samples. This is a project margin below the 80 °C onset of progressive CPU throttling. Repeat after vibration and service checks. [Raspberry Pi thermal guidance](https://www.raspberrypi.com/documentation/computers/raspberry-pi.html#frequency-management-and-thermal-control)
