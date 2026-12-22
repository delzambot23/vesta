#include <stdafx.hpp>
#include <ui/menu/internal.hpp>
#include <ui/menu/combat_widgets.hpp>

namespace ui
{
using namespace ui::menu::detail;
using namespace ui::menu::combat;

void menu_t::draw_aimbot()
{
    begin_combat_page(false);
    auto& global = config::combat_settings.global;
    auto& aa = config::combat_settings.anti_aim;
    const auto aa_uses_key = aa.activation_mode != config::combat_profile::activation::always;
    if (m_weapon_group < 0)
    {
        const auto aim_uses_key = global.aimbot_activation_mode != config::combat_profile::activation::always;
        const auto targeting_rows = global.aimbot_enabled ? (aim_uses_key ? 12 : 11) : 1;
        card_in_column("targeting", "TARGETING", targeting_rows, 0,
                       [&]
                       {
                           master_row(global.aimbot_enabled, global.aimbot_activation_mode);
                           if (global.aimbot_enabled)
                           {
                               if (aim_uses_key)
                                   keybind_row("Key", global.aimbot_key);
                               checks_row(global.aimbot_checks);
                               aim_parts_row(global.aimbot_hitbox_parts);
                               fov_row(global.aimbot_fov, global.aimbot_fov_config, global.aimbot_draw_fov,
                                       global.aimbot_fov_color);
                               humanizer_row(global.aimbot_humanize, global.aimbot_smoothing, global.aimbot_humanizer);
                               multipoint_row(global.aimbot_multipoint, global.aimbot_multipoint_config);
                               prediction_row(global.aimbot_prediction);
                               priority_row(global.aimbot_priority);
                               resolver_row(global.aimbot_resolver);
                               backtrack_row(global.aimbot_backtrack);
                               toggle_row("Lethal Only", global.aimbot_lethal_only);
                           }
                       });
        card_in_column("recoil", "RECOIL CONTROL", 1, 1, [&] { rcs_row(global.aimbot_rcs); });
        if (global.aimbot_enabled)
            card_in_column("penetration", "PENETRATION", 3, 1,
                           [&]
                           {
                               visibility_row(global.aimbot_checks);
                               slider_row("Min Damage", global.aimbot_min_damage, 1.0f, 100.0f, "", 1.0f);
                               damage_override_row(
                                   global.aimbot_min_damage_override_enabled, global.aimbot_min_damage_override,
                                   global.aimbot_min_damage_override_mode, global.aimbot_min_damage_override_key);
                           });
        card_in_column("anti_aim", "ANTI-AIM", aa.enabled ? (aa_uses_key ? 3 : 2) : 1, 1,
                       [&]
                       {
                           master_row(aa.enabled, aa.activation_mode);
                           if (!aa.enabled)
                               return;
                           if (aa_uses_key)
                               keybind_row("Key", aa.key);
                           settings_popup_row(
                               "Angles", 13,
                               [&]
                               {
                                   select_row("Yaw Base", aa.yaw_base, yaw_modes);
                                   slider_row("Yaw Offset", aa.yaw_offset, -180.0f, 180.0f, "°", 1.0f);
                                   select_row("Jitter", aa.jitter_mode, jitter_modes);
                                   slider_row("Jitter Range", aa.jitter_range, 0.0f, 90.0f, "°", 1.0f);
                                   slider_row("Jitter Speed", aa.jitter_speed, 1, 20);
                                   toggle_row("Desync", aa.desync);
                                   slider_row("Desync Amount", aa.desync_amount, 0.0f, 60.0f, "°", 1.0f);
                                   select_row("Desync Side", aa.desync_side, side_modes);
                                   slider_row("Desync Speed", aa.desync_speed, 1, 20);
                                   select_row("Pitch", aa.pitch_mode, pitch_modes);
                                   slider_row("Custom Pitch", aa.pitch_custom, -89.0f, 89.0f, "°", 1.0f);
                                   toggle_row("Roll", aa.roll_enabled);
                                   slider_row("Roll Amount", aa.roll_amount, -50.0f, 50.0f, "°", 1.0f);
                               });
                       });
    }
    else
    {
        auto& group = config::combat_settings.overrides[m_weapon_group];
        card("override", "OVERRIDE SETTINGS", 1, [&] { toggle_row("Inherit Global Settings", group.use_global); });
        if (!group.use_global && global.aimbot_enabled)
        {
            card_in_column("targeting", "TARGETING", 10, 0,
                           [&]
                           {
                               checks_row(group.aimbot_checks);
                               aim_parts_row(group.aimbot_hitbox_parts);
                               fov_row(group.aimbot_fov, group.aimbot_fov_config, global.aimbot_draw_fov,
                                       global.aimbot_fov_color);
                               humanizer_row(group.aimbot_humanize, group.aimbot_smoothing, group.aimbot_humanizer);
                               multipoint_row(group.aimbot_multipoint, group.aimbot_multipoint_config);
                               prediction_row(group.aimbot_prediction);
                               priority_row(group.aimbot_priority);
                               resolver_row(group.aimbot_resolver);
                               backtrack_row(group.aimbot_backtrack);
                               toggle_row("Lethal Only", group.aimbot_lethal_only);
                           });
            card_in_column("recoil", "RECOIL CONTROL", 1, 1, [&] { rcs_row(group.aimbot_rcs); });
            card("penetration", "PENETRATION", 2,
                 [&]
                 {
                     visibility_row(group.aimbot_checks);
                     slider_row("Min Damage", group.aimbot_min_damage, 1.0f, 100.0f, "", 1.0f);
                 });
        }
    }
    end_combat_page();
}
}
