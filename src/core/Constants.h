#pragma once

namespace sim {

// Window
constexpr int WINDOW_WIDTH = 1920;
constexpr int WINDOW_HEIGHT = 1080;
constexpr const char* WINDOW_TITLE = "Attack Simulator";

// Physics
constexpr float PHYSICS_TIMESTEP = 1.0f / 60.0f;
constexpr int VELOCITY_ITERATIONS = 8;
constexpr int POSITION_ITERATIONS = 3;
constexpr float PIXELS_PER_METER = 80.0f;
constexpr float METERS_PER_PIXEL = 1.0f / PIXELS_PER_METER;
constexpr float GRAVITY_X = 0.0f;
constexpr float GRAVITY_Y = 9.81f;

// Ragdoll dimensions (in meters)
constexpr float HEAD_RADIUS = 0.22f;
constexpr float NECK_WIDTH = 0.12f;
constexpr float NECK_HEIGHT = 0.07f;
constexpr float UPPER_TORSO_WIDTH = 0.44f;
constexpr float UPPER_TORSO_HEIGHT = 0.30f;
constexpr float LOWER_TORSO_WIDTH = 0.38f;
constexpr float LOWER_TORSO_HEIGHT = 0.25f;
constexpr float UPPER_ARM_WIDTH = 0.16f;
constexpr float UPPER_ARM_HEIGHT = 0.28f;
constexpr float LOWER_ARM_WIDTH = 0.13f;
constexpr float LOWER_ARM_HEIGHT = 0.26f;
constexpr float HAND_WIDTH = 0.10f;
constexpr float HAND_HEIGHT = 0.12f;
constexpr float UPPER_LEG_WIDTH = 0.16f;
constexpr float UPPER_LEG_HEIGHT = 0.38f;
constexpr float LOWER_LEG_WIDTH = 0.14f;
constexpr float LOWER_LEG_HEIGHT = 0.36f;
constexpr float FOOT_WIDTH = 0.18f;
constexpr float FOOT_HEIGHT = 0.07f;

// Ragdoll mass (kg)
constexpr float TOTAL_MASS = 75.0f;
constexpr float HEAD_MASS_RATIO = 0.08f;
constexpr float UPPER_TORSO_MASS_RATIO = 0.20f;
constexpr float LOWER_TORSO_MASS_RATIO = 0.16f;
constexpr float UPPER_ARM_MASS_RATIO = 0.04f;
constexpr float LOWER_ARM_MASS_RATIO = 0.03f;
constexpr float HAND_MASS_RATIO = 0.01f;
constexpr float UPPER_LEG_MASS_RATIO = 0.08f;
constexpr float LOWER_LEG_MASS_RATIO = 0.05f;
constexpr float FOOT_MASS_RATIO = 0.02f;

// Damage thresholds (impulse in N*s)
constexpr float BRUISE_THRESHOLD = 1500.0f;
constexpr float CUT_THRESHOLD = 4000.0f;
constexpr float FRACTURE_THRESHOLD = 10000.0f;
constexpr float SEVERE_FRACTURE_THRESHOLD = 25000.0f;
constexpr float LETHAL_THRESHOLD = 60000.0f;

// Damage multipliers per body part
constexpr float HEAD_DAMAGE_MULTIPLIER = 1.4f;
constexpr float NECK_DAMAGE_MULTIPLIER = 1.6f;
constexpr float TORSO_DAMAGE_MULTIPLIER = 0.8f;
constexpr float ARM_DAMAGE_MULTIPLIER = 0.5f;
constexpr float LEG_DAMAGE_MULTIPLIER = 0.5f;
constexpr float HAND_DAMAGE_MULTIPLIER = 0.3f;
constexpr float FOOT_DAMAGE_MULTIPLIER = 0.4f;

// Blood
constexpr int MAX_BLOOD_PARTICLES = 15000;
constexpr int MAX_BLOOD_POOLS = 300;
constexpr float BLOOD_PARTICLE_LIFETIME = 8.0f;
constexpr float BLOOD_POOL_GROWTH_RATE = 0.02f;
constexpr float BLOOD_GRAVITY_SCALE = 0.8f;
constexpr float BLOOD_DAMPING = 0.98f;

// Joint limits (radians)
constexpr float NECK_ANGLE_LIMIT = 0.6f;
constexpr float SHOULDER_ANGLE_MIN = -2.8f;
constexpr float SHOULDER_ANGLE_MAX = 0.8f;
constexpr float ELBOW_ANGLE_MIN = -2.4f;
constexpr float ELBOW_ANGLE_MAX = 0.0f;
constexpr float WRIST_ANGLE_LIMIT = 0.8f;
constexpr float SPINE_ANGLE_LIMIT = 0.5f;
constexpr float HIP_ANGLE_MIN = -1.2f;
constexpr float HIP_ANGLE_MAX = 0.6f;
constexpr float KNEE_ANGLE_MIN = 0.0f;
constexpr float KNEE_ANGLE_MAX = 2.6f;
constexpr float ANKLE_ANGLE_LIMIT = 0.5f;

// Interaction
constexpr float THROW_FORCE_MULTIPLIER = 3.0f;
constexpr float MAX_THROW_VELOCITY = 30.0f;
constexpr float DRAG_FREQUENCY = 5.0f;
constexpr float DRAG_DAMPING_RATIO = 0.7f;
constexpr float MOUSE_JOINT_MAX_FORCE = 8000.0f;

// UI
constexpr int DAMAGE_PANEL_WIDTH = 280;
constexpr int DAMAGE_PANEL_HEIGHT = 520;
constexpr int DAMAGE_PANEL_MARGIN = 15;
constexpr int UI_FONT_SIZE = 14;
constexpr int UI_TITLE_FONT_SIZE = 18;

// Room
constexpr float ROOM_WIDTH_METERS = 22.0f;
constexpr float ROOM_HEIGHT_METERS = 12.0f;
constexpr float WALL_THICKNESS = 0.5f;

// AI Behavior
constexpr float PAIN_THRESHOLD_LOW = 10.0f;
constexpr float PAIN_THRESHOLD_HIGH = 40.0f;
constexpr float FEAR_BUILDUP_RATE = 0.3f;
constexpr float FEAR_DECAY_RATE = 0.05f;
constexpr float FLEE_SPEED = 3.0f;
constexpr float STUMBLE_CHANCE = 0.3f;
constexpr float CONSCIOUSNESS_PAIN_FACTOR = 0.02f;
constexpr float ADRENALINE_DURATION = 5.0f;
constexpr float MOTOR_STRENGTH_BASE = 200.0f;
constexpr float MOTOR_STRENGTH_INJURED = 80.0f;

// Rendering
constexpr int TARGET_FPS = 60;
constexpr float FRAME_TIME = 1.0f / TARGET_FPS;

} // namespace sim
