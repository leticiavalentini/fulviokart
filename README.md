# Kart Movement Prototype (Unreal Engine C++)

A gameplay programming prototype implementing a **custom kart movement controller** in Unreal Engine using C++.

The project focuses on building responsive arcade-style vehicle movement **without relying on Unreal's built-in vehicle physics**, giving full control over acceleration, braking, steering, and movement smoothing.

This prototype was built to explore **gameplay feel, frame-rate independent movement, and input-driven vehicle systems**.

---

# Demo

*(Insert gameplay GIF or video here)*

Example:

```
/media/kart_demo.gif
```

Recommended capture clips:

- accelerating from rest
- braking and reversing
- steering at speed
- smooth coasting when input stops

---

# Core Gameplay Features

## Arcade-Style Kart Movement

The kart movement is implemented manually rather than using Unreal's vehicle system.

Each frame the actor:

1. Updates speed based on player input  
2. Computes steering rotation  
3. Generates a forward velocity vector  
4. Smooths the velocity  
5. Moves and rotates the actor  

Movement is applied using:

- `AddActorWorldOffset`
- `AddActorWorldRotation`

This approach allows **precise tuning of movement feel**, which is often preferred in arcade racing games.

---

# Movement Model

The kart speed is controlled through a simple state-driven acceleration system.

## Acceleration

When the player presses forward:

```cpp
MoveSpeed += Acceleration * Input * DeltaTime;
```

This produces smooth, frame-rate independent acceleration.

Speed is clamped to a configurable maximum:

```cpp
MoveSpeed = FMath::Clamp(
    MoveSpeed,
    -MaxReverseSpeed,
    MaxSpeed
);
```

---

## Braking

When the player presses reverse while the kart is moving forward, braking is applied instead of immediate reversal.

```cpp
MoveSpeed += BrakeStrength * Input * DeltaTime;
```

This creates a more natural driving feel.

---

## Reverse

Once the kart reaches zero velocity, reverse acceleration begins.

```cpp
MoveSpeed += ReverseAcceleration * Input * DeltaTime;
```

Reverse speed is intentionally capped lower than forward speed to maintain control.

---

## Natural Coasting

When no input is applied, the kart slows down gradually:

```cpp
MoveSpeed = FMath::FInterpTo(
    MoveSpeed,
    0.f,
    DeltaTime,
    CoastFriction
);
```

This prevents unnatural instant stops.

---

# Steering System

Steering is input-driven and applied as yaw rotation:

```cpp
float YawDelta = RightInput * TurnSpeed * DeltaTime;
```

The system ignores very small inputs to avoid noise from analog sticks:

```cpp
if (FMath::Abs(RightInput) < 0.1f)
    return 0.f;
```

Rotation is only applied when necessary.

---

# Velocity Smoothing

To avoid sudden movement changes, velocity is interpolated toward the target velocity:

```cpp
CurrentVelocity = FMath::VInterpTo(
    CurrentVelocity,
    Velocity,
    DeltaTime,
    5.f
);
```

This creates smoother motion and improves perceived responsiveness.

---

# Architecture Overview

Core update loop:

```
Tick()
 ├─ UpdateSpeed()
 ├─ ComputeSteering()
 ├─ CalculateForwardVelocity()
 ├─ SmoothVelocity()
 ├─ ApplyMovement()
 └─ ApplyRotation()
```

Separating these responsibilities keeps the system **easy to tune and extend**.

---

# Why Not Use Unreal's Vehicle System?

Unreal’s vehicle framework is powerful but often **overkill for arcade-style driving**.

Building the movement manually provides:

- tighter gameplay control
- simpler debugging
- easier experimentation with mechanics like drifting or boosting
- reduced physics overhead

This approach is common in **arcade racers like Mario Kart** where feel is more important than realism.

---

# Possible Extensions

Future gameplay systems that could build on this controller:

### Gameplay Features

- drifting mechanics
- boost pads
- power-ups
- lap system
- checkpoints
- AI karts

### Technical Improvements

- speed-based steering scaling
- ground detection
- suspension system
- camera follow system
- multiplayer replication

---

# Learning Goals

This prototype explores several gameplay programming topics:

- frame-rate independent movement
- input systems in Unreal
- actor-based movement
- velocity interpolation
- arcade vehicle control design
- gameplay debugging techniques

---

# Tech Stack

Engine: **Unreal Engine**  
Language: **C++**
