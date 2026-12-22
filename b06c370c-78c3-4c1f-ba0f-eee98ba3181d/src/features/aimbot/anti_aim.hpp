#pragma once

#include <features/aimbot/command_ring.hpp>

namespace features::aimbot
{
class anti_aim_t
{
public:
    void tick();
    void reset();

private:
    [[nodiscard]] static float pick_side(int mode, int& state, int speed, float& held) noexcept;
    command_ring_writer m_writer{};
    int m_side{1};
    int m_tick{};
    float m_spin{};
};

inline anti_aim_t& anti_aim()
{
    static anti_aim_t value{};
    return value;
}
}
