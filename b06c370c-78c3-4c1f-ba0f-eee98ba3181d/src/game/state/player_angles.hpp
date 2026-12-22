#pragma once

#include <concepts>
#include <foundation/math/vector.hpp>
#include <game/state/snapshot.hpp>

namespace game::detail
{
template<typename t>
concept exposes_angles = requires(const t& value) { value.angles; };
template<typename t>
concept exposes_view_angles = requires(const t& value) { value.view_angles; };
template<typename t>
concept exposes_eye_angles = requires(const t& value) { value.eye_angles; };

[[nodiscard]] inline foundation::vec3 eye_angles(const player_snapshot& player) noexcept
{
    if constexpr (exposes_angles<player_snapshot>)
        return player.angles;
    else if constexpr (exposes_view_angles<player_snapshot>)
        return player.view_angles;
    else if constexpr (exposes_eye_angles<player_snapshot>)
        return player.eye_angles;
    else
        return {};
}
}
