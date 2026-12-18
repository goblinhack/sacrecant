//
// Copyright goblinhack@gmail.com
//

#include "my_callstack.hpp"
#include "my_tps.hpp"

[[nodiscard]] auto templates_init() -> bool
{
  TRACE();

  // clang-format off
  /* begin shell marker1 */
  /* shell for i in $(find things -name "*.cpp" | xargs grep -h "^..nodiscard.. auto tp_load" | sort | awk '{print $3}' | cut -d'(' -f1 ) */
  /* shell do */
  /* shell echo "  if (!$i()) { return false; }" */
  /* shell done */
  if (!tp_load_argusul()) { return false; }
  if (!tp_load_barrel()) { return false; }
  if (!tp_load_bat_minion()) { return false; }
  if (!tp_load_bat_mob()) { return false; }
  if (!tp_load_bat()) { return false; }
  if (!tp_load_beam_of_energy()) { return false; }
  if (!tp_load_beam_of_fire()) { return false; }
  if (!tp_load_blitzhound()) { return false; }
  if (!tp_load_boost_devoted_thrust()) { return false; }
  if (!tp_load_boots_fire()) { return false; }
  if (!tp_load_boots_spider()) { return false; }
  if (!tp_load_border()) { return false; }
  if (!tp_load_boss1()) { return false; }
  if (!tp_load_boss2_tentacles()) { return false; }
  if (!tp_load_boss2()) { return false; }
  if (!tp_load_boss3()) { return false; }
  if (!tp_load_boss4()) { return false; }
  if (!tp_load_boss5()) { return false; }
  if (!tp_load_brazier()) { return false; }
  if (!tp_load_bridge()) { return false; }
  if (!tp_load_buff_good_luck()) { return false; }
  if (!tp_load_buff_immune_fire()) { return false; }
  if (!tp_load_buff_invis()) { return false; }
  if (!tp_load_buff_levit()) { return false; }
  if (!tp_load_buff_protection()) { return false; }
  if (!tp_load_buff_resistant_fire()) { return false; }
  if (!tp_load_buff_stealth()) { return false; }
  if (!tp_load_buff_tireless()) { return false; }
  if (!tp_load_chasm()) { return false; }
  if (!tp_load_chest()) { return false; }
  if (!tp_load_chocolate_frog()) { return false; }
  if (!tp_load_cleaner()) { return false; }
  if (!tp_load_clover()) { return false; }
  if (!tp_load_clown_meat()) { return false; }
  if (!tp_load_coil_eel()) { return false; }
  if (!tp_load_copious_chest()) { return false; }
  if (!tp_load_corridor()) { return false; }
  if (!tp_load_cursor_at()) { return false; }
  if (!tp_load_cursor_path()) { return false; }
  if (!tp_load_death_fungus()) { return false; }
  if (!tp_load_debuff_bad_luck()) { return false; }
  if (!tp_load_debuff_enthrall()) { return false; }
  if (!tp_load_debuff_holding()) { return false; }
  if (!tp_load_debuff_poison()) { return false; }
  if (!tp_load_dirt()) { return false; }
  if (!tp_load_door_locked()) { return false; }
  if (!tp_load_door_secret()) { return false; }
  if (!tp_load_door_unlocked()) { return false; }
  if (!tp_load_effect_attack()) { return false; }
  if (!tp_load_effect_blood()) { return false; }
  if (!tp_load_effect_enthrall()) { return false; }
  if (!tp_load_effect_holding()) { return false; }
  if (!tp_load_effect_orange_explosion()) { return false; }
  if (!tp_load_effect_protection()) { return false; }
  if (!tp_load_effect_ripple()) { return false; }
  if (!tp_load_effect_sparks1()) { return false; }
  if (!tp_load_effect_sparks2()) { return false; }
  if (!tp_load_effect_sparks3()) { return false; }
  if (!tp_load_effect_sparks4()) { return false; }
  if (!tp_load_effect_spell_target()) { return false; }
  if (!tp_load_effect_teleport()) { return false; }
  if (!tp_load_effect_white_explosion()) { return false; }
  if (!tp_load_entrance()) { return false; }
  if (!tp_load_exit_closed()) { return false; }
  if (!tp_load_exit()) { return false; }
  if (!tp_load_explosion()) { return false; }
  if (!tp_load_eyes_in_a_jar()) { return false; }
  if (!tp_load_fairy_cake()) { return false; }
  if (!tp_load_fire_magical()) { return false; }
  if (!tp_load_fire_spready()) { return false; }
  if (!tp_load_fire()) { return false; }
  if (!tp_load_floor()) { return false; }
  if (!tp_load_foliage()) { return false; }
  if (!tp_load_gas_death()) { return false; }
  if (!tp_load_gas_explosive()) { return false; }
  if (!tp_load_gas_life()) { return false; }
  if (!tp_load_glorp()) { return false; }
  if (!tp_load_grass()) { return false; }
  if (!tp_load_haunt_mob()) { return false; }
  if (!tp_load_haunt()) { return false; }
  if (!tp_load_horseshoe()) { return false; }
  if (!tp_load_key()) { return false; }
  if (!tp_load_kobalos_mob()) { return false; }
  if (!tp_load_kobalos()) { return false; }
  if (!tp_load_lava_bg()) { return false; }
  if (!tp_load_lava()) { return false; }
  if (!tp_load_level_boss()) { return false; }
  if (!tp_load_level_closed()) { return false; }
  if (!tp_load_level_curr()) { return false; }
  if (!tp_load_level_final()) { return false; }
  if (!tp_load_level_locked()) { return false; }
  if (!tp_load_level_next()) { return false; }
  if (!tp_load_level_open()) { return false; }
  if (!tp_load_level_select_bg()) { return false; }
  if (!tp_load_level_treasure()) { return false; }
  if (!tp_load_life_fungus()) { return false; }
  if (!tp_load_magic_wall()) { return false; }
  if (!tp_load_mantisman()) { return false; }
  if (!tp_load_minotorte()) { return false; }
  if (!tp_load_mummy()) { return false; }
  if (!tp_load_obsidian()) { return false; }
  if (!tp_load_ogrik()) { return false; }
  if (!tp_load_pale_eel()) { return false; }
  if (!tp_load_phantom_mob()) { return false; }
  if (!tp_load_phantom()) { return false; }
  if (!tp_load_pillar()) { return false; }
  if (!tp_load_pirnana()) { return false; }
  if (!tp_load_player1()) { return false; }
  if (!tp_load_player2()) { return false; }
  if (!tp_load_player3()) { return false; }
  if (!tp_load_player4()) { return false; }
  if (!tp_load_player5()) { return false; }
  if (!tp_load_pot_disloc()) { return false; }
  if (!tp_load_pot_healing()) { return false; }
  if (!tp_load_pot_incin()) { return false; }
  if (!tp_load_pot_invis()) { return false; }
  if (!tp_load_pot_levit()) { return false; }
  if (!tp_load_pot_prot()) { return false; }
  if (!tp_load_pot_stealth()) { return false; }
  if (!tp_load_pot_tireless()) { return false; }
  if (!tp_load_proj_energy()) { return false; }
  if (!tp_load_proj_fire_slow()) { return false; }
  if (!tp_load_proj_fire()) { return false; }
  if (!tp_load_pyro_fungus()) { return false; }
  if (!tp_load_reeds()) { return false; }
  if (!tp_load_ring_life()) { return false; }
  if (!tp_load_ring_war()) { return false; }
  if (!tp_load_rock()) { return false; }
  if (!tp_load_rubble()) { return false; }
  if (!tp_load_sac_blood_pact()) { return false; }
  if (!tp_load_sac_clumsy()) { return false; }
  if (!tp_load_sac_crit_more()) { return false; }
  if (!tp_load_sac_defenceless()) { return false; }
  if (!tp_load_sac_fumble_more()) { return false; }
  if (!tp_load_sac_glass_bones()) { return false; }
  if (!tp_load_sac_healing_drain()) { return false; }
  if (!tp_load_sac_hollow_bones()) { return false; }
  if (!tp_load_sac_noisy()) { return false; }
  if (!tp_load_sac_poison_blood()) { return false; }
  if (!tp_load_sac_poor_vision()) { return false; }
  if (!tp_load_sac_power_crazed()) { return false; }
  if (!tp_load_sac_sickly_health()) { return false; }
  if (!tp_load_sac_soul_feast()) { return false; }
  if (!tp_load_sac_tunnel_vision()) { return false; }
  if (!tp_load_sac_unlucky()) { return false; }
  if (!tp_load_sac_wall_walker()) { return false; }
  if (!tp_load_sac_weaponless()) { return false; }
  if (!tp_load_sac_wooden_leg()) { return false; }
  if (!tp_load_skeleton_mob()) { return false; }
  if (!tp_load_skeleton()) { return false; }
  if (!tp_load_skullferno()) { return false; }
  if (!tp_load_smoke()) { return false; }
  if (!tp_load_spell_broken_earth()) { return false; }
  if (!tp_load_spell_caustic_gas()) { return false; }
  if (!tp_load_spell_cloud_death()) { return false; }
  if (!tp_load_spell_deep_cover()) { return false; }
  if (!tp_load_spell_dispel_obstacles()) { return false; }
  if (!tp_load_spell_enthrall_monst()) { return false; }
  if (!tp_load_spell_fungus_amongus()) { return false; }
  if (!tp_load_spell_hellish_onslaught()) { return false; }
  if (!tp_load_spell_holding()) { return false; }
  if (!tp_load_spell_level_warp()) { return false; }
  if (!tp_load_spell_poison_spray()) { return false; }
  if (!tp_load_spell_stone()) { return false; }
  if (!tp_load_spell_watery_grave()) { return false; }
  if (!tp_load_spell_wildfire_storm()) { return false; }
  if (!tp_load_spider_baby()) { return false; }
  if (!tp_load_spider()) { return false; }
  if (!tp_load_spiderweb()) { return false; }
  if (!tp_load_staff_energy()) { return false; }
  if (!tp_load_staff_fire()) { return false; }
  if (!tp_load_steam()) { return false; }
  if (!tp_load_teleport()) { return false; }
  if (!tp_load_temple()) { return false; }
  if (!tp_load_trap_chasm()) { return false; }
  if (!tp_load_trap_gas_death()) { return false; }
  if (!tp_load_trap_gas_explosive()) { return false; }
  if (!tp_load_vault()) { return false; }
  if (!tp_load_voider()) { return false; }
  if (!tp_load_wall()) { return false; }
  if (!tp_load_wand_energy()) { return false; }
  if (!tp_load_wand_fire()) { return false; }
  if (!tp_load_water_deep()) { return false; }
  if (!tp_load_water()) { return false; }
  /* end shell marker1 */
  // clang-format on

  return true;
}
