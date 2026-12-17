# Keshav Mittal: Projects

Electrical Engineering student at IIT Delhi, working across software, machine learning, embedded systems and vehicle electronics.

| Project | What it is | Tools |
| --- | --- | --- |
| [Clearway](https://github.com/keshavmittaliitd/Clearway) | Predicts aircraft conflicts exactly and suggests safe fixes | Python |
| [Song genre from lyrics](Software/Predicting_Song_Genre.ipynb) | Text classifier that predicts a song's genre | Python, TF-IDF, LinearSVC |
| [Speedometer and overspeed warning](Digital/speedometer.v) | Digital speedometer for an FPGA | Verilog |
| [Torque vectoring and traction control](Formula%20Student/VDCMittal.slx) | Rear-wheel torque control for an electric race car | MATLAB Simulink |
| [BSPD](Formula%20Student/BSPD.slx) and [TSAL Green](Formula%20Student/TSAL_Green.slx) | Safety circuits for an electric race car | MATLAB Simulink |
| [Line follower robot](Embedded/Line_follower_robot.ino) | Robot that follows a line on its own | Arduino, IR and colour sensors |
| [Weight hauler](Embedded/Weight_hauler.ino) | Motorised hauling system with sensor feedback | Arduino, CAD, gear design |

## Software and machine learning

### [Clearway: air traffic conflict detection](https://github.com/keshavmittaliitd/Clearway)

An event-driven engine that calculates the exact time two aircraft will come too close, instead of checking positions at fixed time steps. For each conflict it tests 28 manoeuvres and suggests the cheapest safe ones.

Verified against an independent brute-force checker on 10,000 random scenarios (280,000 aircraft pairs) with zero disagreements.

### [Song genre from lyrics](Software/Predicting_Song_Genre.ipynb)

Predicts a song's genre, out of 10, using only its lyrics. The text is turned into TF-IDF features and classified with a linear SVM. Tested on 51,950 songs.

| Test | Accuracy |
| --- | --- |
| Always guessing the most common genre | 43.9% |
| **Model, on artists it has never seen** | **49.9%** |
| Same model, with the same artists in training and testing | 56.3% |

**What I found:** a random split made the model look about 6 points better than it is, because it was partly recognising artists instead of genres. Keeping each artist on one side gives the honest score.

**The trade-off:** the model gives small genres extra weight. In a validation run, removing that weight raised accuracy from 48.7% to 62.4%, but macro F1, which counts every genre equally, fell from 0.25 to 0.19.

Data: [Multi-Lingual Lyrics for Genre Classification](https://www.kaggle.com/datasets/mateibejan/multilingual-lyrics-for-genre-classification) by Matei Bejan.



## Digital design and embedded systems

### [Speedometer and overspeed warning](Digital/speedometer.v)

A digital speedometer in Verilog, built from RTL modules and synchronous state machines. Threshold logic triggers a warning when the speed is too high, and separate modules drive the peripherals.

### [Line follower robot](Embedded/Line_follower_robot.ino)

An Arduino UNO robot that navigates on its own using IR and colour sensors. It uses PID control to stay on the line and a state machine to decide what to do next.
[Line follower robot on the track](https://drive.google.com/drive/folders/1aF3Is7GXAm4-Lz93IsoRF-9ppzVvwSjv?usp=drive_link)

### [Weight hauler](Embedded/Weight_hauler.ino)

A mechanical hauling system that combines CAD modelling, shaft and gear-train power transmission, and automated control with sensor feedback.
[Weight Hauler](https://drive.google.com/drive/folders/1YDue-0aRGAV1yfYwM7951nlrHVEfSnxk?usp=sharing)

## Formula Student electric car

Built with the Formula Student team at IIT Delhi (AXLR8R Formula Racing). These files open in MATLAB Simulink.

### [Torque vectoring and traction control](Formula%20Student/VDCMittal.slx)

A closed-loop model that controls the torque of the two rear wheels separately. It works in layers:

1. **Wheel loads:** estimates the vertical load on each wheel from the car's acceleration and speed.
2. **Yaw target:** works out how fast the car should be turning, from the steering angle and speed.
3. **Slip targets:** compares the target and actual yaw rate and sets a target slip for each rear wheel.
4. **Torque:** a PI controller per rear wheel turns the slip error into a torque command.

The car itself is a three-degree-of-freedom dual-track body with a Magic Formula tyre model at each wheel.

![Simulink model of the torque vectoring and traction control system](images/torque_vectoring.png)

### [BSPD: Brake System Plausibility Device](Formula%20Student/BSPD.slx)

A safety circuit that triggers the car's shutdown circuit when hard braking and high motor current happen together, or when a sensor reading cannot be trusted.

- **Range check:** comparators test that each sensor signal is inside its valid range, which catches a broken or shorted sensor.
- **Threshold check:** comparators test the brake and current signals against their limits.
- **Trigger:** logic combines both checks, and an RC and comparator stage drives the shutdown output. Separate LEDs show which check failed.

![Simulink model of the BSPD circuit](images/bspd.png)

<details>
<summary>Inside the BSPD subsystems</summary>

**Threshold check for the brake and current sensors**

![Threshold check circuit](images/bspd_threshold_check.png)

**Range check, combining both sensors**

![Range error logic](images/bspd_range_error.png)

**Range check for one sensor.** The current sensor is shown; the brake sensor uses the same design.

![Out-of-range check circuit for one sensor](images/bspd_sensor_range_check.png)

</details>

### [TSAL Green: Tractive System Active Light](Formula%20Student/TSAL_Green.slx)

The circuit for the green light that shows the high-voltage system is off. The light comes on only when no high voltage is detected, the main and pre-charge relays are open, and no fault is stored.

- **Voltage detection:** a comparator with an optocoupler keeps the high-voltage side isolated from the logic.
- **Fault detection:** logic gates compare the relay states with each other and flag combinations that should not happen.
- **Latch:** an SR latch stores a fault, so the light stays off after the fault has passed.

![Simulink model of the TSAL Green circuit](images/tsal_green.png)
