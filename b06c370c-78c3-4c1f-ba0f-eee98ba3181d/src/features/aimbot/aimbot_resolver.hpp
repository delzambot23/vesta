#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>
#include <optional>
#include <foundation/math/vector.hpp>
#include <game/body/body.hpp>
#include <game/state/player_angles.hpp>

namespace features::aimbot::detail
{
struct resolver_result
{
    float delta{};
    foundation::vec3 pivot{};
};

[[nodiscard]] inline int bone_for_hitgroup(const game::player_snapshot& player, const int hitgroup)
{
    for (const auto& hb : player.hitboxes)
    {
        if (hb.index < 0 || hb.bone < 0 || hb.bone >= 128)
            continue;
        if (game::hitbox_data().hitgroup_from_hitbox(hb.index) == hitgroup)
            return hb.bone;
    }
    return -1;
}

[[nodiscard]] inline bool bone_world(const game::skeleton_reader::data& bones, const int index, foundation::vec3& out)
{
    if (index < 0 || index >= 128 || !bones.is_valid())
        return false;
    out = bones.bones[index].to_world(foundation::vec3{});
    return std::isfinite(out.x) && std::isfinite(out.y) && std::isfinite(out.z);
}

[[nodiscard]] inline std::optional<resolver_result> resolve(const game::player_snapshot& player,
                                                            const float max_desync)
{
    const auto left_bone = bone_for_hitgroup(player, 4);
    const auto right_bone = bone_for_hitgroup(player, 5);

    foundation::vec3 left{}, right{}, pivot{};
    if (!bone_world(player.bones, left_bone, left) || !bone_world(player.bones, right_bone, right) ||
        !bone_world(player.bones, 0, pivot))
        return std::nullopt;

    const auto shoulder = left - right;
    if (shoulder.length_sqr() < 4.0f)
        return std::nullopt;

    const foundation::vec3 forward{shoulder.y, -shoulder.x, 0.0f};
    const auto body_yaw = foundation::look_at_angles(pivot, pivot + forward).y;
    const auto eye_yaw = game::detail::eye_angles(player).y;
    if (!std::isfinite(body_yaw) || !std::isfinite(eye_yaw))
        return std::nullopt;

    auto delta = foundation::wrap_yaw(eye_yaw - body_yaw);
    if (std::abs(delta) < 1.5f || std::abs(delta) > 70.0f)
        return std::nullopt;

    delta = std::clamp(delta, -max_desync, max_desync);
    return resolver_result{delta, pivot};
}

[[nodiscard]] inline foundation::vec3 unrotate(const foundation::vec3& point, const foundation::vec3& pivot,
                                               const float degrees)
{
    const auto radians = degrees * (std::numbers::pi_v<float> / 180.0f);
    const auto cosine = std::cos(radians);
    const auto sine = std::sin(radians);
    const auto offset = point - pivot;
    return {pivot.x + offset.x * cosine - offset.y * sine, pivot.y + offset.x * sine + offset.y * cosine, point.z};
}
}
