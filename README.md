# Flood-Resistant House

A model community centre that floats when it floods and winches itself back to where it started. Team project for ENGG1100 at UQ, graded 7.

![CAD model](photos/cad.png)

I did the CAD, the circuit, the wiring and the code.

<p>
  <img src="photos/control_module_driver_side.jpg" width="420" alt="Buck converter and motor driver">
  <img src="photos/control_module_mega_side.jpg" width="420" alt="Mega 2560">
</p>

## How it works

Two motors wind cables that run down to the base plate. Letting cable out lets the house rise with the water, and winding it in pulls it back down over its original spot.

An infrared remote runs the motors together or one at a time. They only turn while a button is held, and stop within a quarter of a second if the signal drops out.

Testing the winches with a weight:

![Winch test](photos/winch_test.gif)

## Hardware

| | |
|---|---|
| Controller | Elegoo Mega 2560 |
| Motor driver | TB6612FNG |
| Power | 12 V supply, buck converter for the electronics |
| Control | IR remote and receiver |

**What I'd change:** the buck converter's 5 V goes into the Mega's Vin pin, which is meant for 7 to 12 V. It worked, but it should go to the 5V pin.

## See more

- [Circuit diagram](drawings/circuit_diagram.png)
- [CAD drawings](drawings/cad_drawings.pdf)
- [Code](flood_house_remote/flood_house_remote.ino)
- **Videos:** [winch test](videos/winch_test.mp4) · [first breadboard prototype](videos/breadboard_prototype.mp4)
