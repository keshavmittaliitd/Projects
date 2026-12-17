# Keshav Mittal: Projects

Electrical Engineering student at IIT Delhi, working across software, machine learning, embedded systems and vehicle electronics.

| Project | What it is | Tools |
| --- | --- | --- |
| [Clearway](https://github.com/keshavmittaliitd/Clearway) | Predicts aircraft conflicts exactly and suggests safe fixes | Python |
| [Song genre from lyrics](Predicting_Song_Genre.ipynb) | Text classifier that predicts a song's genre | Python, TF-IDF, LinearSVC |
| [Speedometer and overspeed warning](speedometer.v) | Digital speedometer for an FPGA | Verilog |
| [Torque vectoring and traction control](VDCMittal.slx) | Preliminary Control model for an electric race car | MATLAB Simulink |
| [BSPD](BSPD.slx) and [TSAL Green](TSAL_Green.slx) | Safety circuits for an electric race car | MATLAB Simulink |
| [Line follower robot](Line_follower_robot.ino) | Robot that follows a line on its own | Arduino, IR and colour sensors |
| [Weight hauler](Weight_hauler.ino) | Motorised hauling system with sensor feedback | Arduino, CAD, gear design |

## Software and machine learning

### [Clearway: air traffic conflict detection](https://github.com/keshavmittaliitd/Clearway)

An event-driven engine that calculates the exact time two aircraft will come too close, instead of checking positions at fixed time steps. For each conflict it tests 28 manoeuvres and suggests the cheapest safe ones.

Verified against an independent brute-force checker on 10,000 random scenarios (280,000 aircraft pairs) with zero disagreements.

### [Song genre from lyrics](Predicting_Song_Genre.ipynb)

Classifies songs by genre using only their lyrics. The text is cleaned, turned into TF-IDF features and classified with LinearSVC.

## Digital design and embedded systems

### [Speedometer and overspeed warning](speedometer.v)

A digital speedometer in Verilog, built from RTL modules and synchronous state machines. Threshold logic triggers a warning when the speed is too high, and separate modules drive the peripherals.

### [Line follower robot](Line_follower_robot.ino)

An Arduino UNO robot that navigates on its own using IR and colour sensors. It uses PID control to stay on the line and a state machine to decide what to do next.

### [Weight hauler](Weight_hauler.ino)

A mechanical hauling system that combines CAD modelling, shaft and gear-train power transmission, and automated control with sensor feedback.

## Formula Student electric car

Built with the Formula Student team at IIT Delhi (AXLR8R Formula Racing). These files open in MATLAB Simulink.

### [Torque vectoring and traction control](VDCMittal.slx)

A foundational model with closed-loop PI controllers and a vehicle dynamics model. It regulates wheel slip and shares torque between the motors.

### [BSPD](BSPD.slx) and [TSAL Green](TSAL_Green.slx)

- **Brake System Plausibility Device (BSPD):** detects a brake fault condition and triggers a shutdown.
- **Tractive System Active Light (TSAL), green state:** the switching logic for the car's high-voltage status light.

Both were designed and checked in simulation across different operating conditions.
