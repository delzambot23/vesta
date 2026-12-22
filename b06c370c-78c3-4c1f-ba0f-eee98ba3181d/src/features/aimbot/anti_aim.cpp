#include <stdafx.hpp>
#include <features/aimbot/anti_aim.hpp>
#include <config/settings.hpp>
#include <foundation/math/random.hpp>

namespace features::aimbot
{
namespace
{
constexpr float k_max_yaw{180.0f};

[[nodiscard]] float apply_base(const int mode, const float base, float& spin)
{
    switch (mode)
    {
    case config::combat_profile::anti_aim_settings::backward:
        return foundation::wrap_yaw(base + 180.0f);
    case config::combat_profile::anti_aim_settings::left:
        return foundation::wrap_yaw(base + 90.0f);
    case config::combat_profile::anti_aim_settings::right:
        return foundation::wrap_yaw(base - 90.0f);
    case config::combat_profile::anti_aim_settings::spin:
        spin = foundation::wrap_yaw(spin + 14.0f);
        return foundation::wrap_yaw(base + spin);
    default:
        return base;
    }
}
}

float anti_aim_t::pick_side(const int mode, int& state, const int speed, float& held) noexcept
{
    switch (mode)
    {
    case config::combat_profile::anti_aim_settings::switch_side:
        if (++state >= speed)
        {
            state = 0;
            held = -held;
        }
        return held;
    case config::combat_profile::anti_aim_settings::random_side:
        if (++state >= speed)
        {
            state = 0;
            held = foundation::random_chance(50.0f) ? 1.0f : -1.0f;
        }
        return held;
    default:
        return 1.0f;
    }
}

void anti_aim_t::tick()
{
    const auto snapshot = config::get_runtime_snapshot();
    if (!snapshot)
        return;
    const auto& cfg = snapshot->combat.anti_aim;

    if (!cfg.enabled || !config::combat_profile::activation_active(cfg.activation_mode, cfg.key))
    {
        m_writer.reset();
        return;
    }

    foundation::vec3 base{};
    if (!m_writer.begin(base))
        return;

    auto yaw = foundation::wrap_yaw(apply_base(cfg.yaw_base, base.y, m_spin) + cfg.yaw_offset);

    if (cfg.jitter_mode != config::combat_profile::anti_aim_settings::static_jitter)
    {
        const auto range = std::clamp(cfg.jitter_range, 0.0f, 90.0f);
        if (cfg.jitter_mode == config::combat_profile::anti_aim_settings::random_jitter)
            yaw = foundation::wrap_yaw(yaw + foundation::random_float(-range, range));
        else if (++m_tick >= std::max(cfg.jitter_speed, 1))
        {
            m_tick = 0;
            m_side = -m_side;
        }
        if (cfg.jitter_mode == config::combat_profile::anti_aim_settings::switch_jitter)
            yaw = foundation::wrap_yaw(yaw + range * static_cast<float>(m_side));
    }

    if (cfg.desync)
        yaw = foundation::wrap_yaw(
            yaw + pick_side(cfg.desync_side, m_tick, std::max(cfg.desync_speed, 1), m_side) *
                      std::clamp(cfg.desync_amount, 0.0f, 60.0f));

    auto pitch = base.x;
    switch (cfg.pitch_mode)
    {
    case config::combat_profile::anti_aim_settings::down:
        pitch = 89.0f;
        break;
    case config::combat_profile::anti_aim_settings::up:
        pitch = -89.0f;
        break;
    case config::combat_profile::anti_aim_settings::custom:
        pitch = std::clamp(cfg.pitch_custom, -89.0f, 89.0f);
        break;
    default:
        break;
    }

    m_writer.commit(pitch, std::clamp(yaw, -k_max_yaw, k_max_yaw), cfg.roll_enabled ? cfg.roll_amount : 0.0f,
                    cfg.roll_enabled);
}

void anti_aim_t::reset()
{
    m_writer.reset();
    m_side = 1;
    m_tick = 0;
    m_spin = 0.0f;
}
}
