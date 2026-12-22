#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <game/state/snapshot.hpp>

namespace features::aimbot::detail
{
class backtrack_t
{
public:
    static constexpr std::size_t k_max_samples{8};
    static constexpr float k_max_window{0.2f};

    struct sample
    {
        game::skeleton_reader::data bones{};
        float simulation_time{};
    };

    void record(const std::vector<game::player_snapshot>& players)
    {
        for (const auto& player : players)
        {
            if (!player.pawn || !player.bones.is_valid() || !std::isfinite(player.simulation_time))
                continue;
            auto& entry = m_entries[player.pawn];
            entry.samples[entry.next] = {player.bones, player.simulation_time};
            entry.next = (entry.next + 1) % k_max_samples;
            entry.count = std::min(entry.count + 1, k_max_samples);
        }
    }

    [[nodiscard]] const game::skeleton_reader::data* rewind(const game::player_snapshot& player,
                                                            const float target_time) const
    {
        const auto it = m_entries.find(player.pawn);
        if (it == m_entries.end() || it->second.count == 0)
            return nullptr;

        const game::skeleton_reader::data* best{};
        auto best_error = k_max_window;
        for (std::size_t i = 0; i < it->second.count; ++i)
        {
            const auto& candidate = it->second.samples[i];
            if (candidate.simulation_time >= player.simulation_time)
                continue;
            const auto error = std::abs(player.simulation_time - candidate.simulation_time);
            if (error < best_error)
            {
                best_error = error;
                best = &candidate.bones;
            }
        }
        return best;
    }

    void reset() { m_entries.clear(); }

private:
    struct entry
    {
        std::array<sample, k_max_samples> samples{};
        std::size_t count{};
        std::size_t next{};
    };

    std::unordered_map<std::uintptr_t, entry> m_entries{};
};
}
