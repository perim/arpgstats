#include "arpgstats.h"
#include "external/libdicey/tests/perf_common.h"

#include <array>
#include <cstdint>
#include <vector>

static arpg::entity make_combat_entity()
{
	arpg::entity e;
	for (int p = 0; p < arpg::power_types; ++p)
	{
		e.powers[p].current = perten_from_percent(500);
		e.powers[p].enhanced = perten_from_percent(100);
		e.powers[p].excess = perten_from_percent(50);
		e.statuses[arpg::power_status_index(arpg::power_maximum, p)] = perten_from_percent(1000);
		e.statuses[arpg::power_status_index(arpg::power_regeneration_rate, p)] = perten_from_percent(5);
	}
	e.statuses[arpg::damage_distribution_index(0, 0)] = perten_from_percent(70);
	e.statuses[arpg::damage_distribution_index(0, 1)] = perten_from_percent(30);
	e.statuses_original = e.statuses;

	arpg::skill sk;
	sk.skill = 1;
	sk.cost_type = 0;
	sk.cost = 1;
	sk.windup_time = 1;
	sk.animation_time = 1;
	sk.cooldown_time = 2;
	for (int s = 0; s < arpg::skill_slots; ++s)
	{
		e.set_skill(s, sk);
	}
	return e;
}

int main()
{
	arpg::damage_mods offense;
	offense.fill(100);
	offense[arpg::damage_dot_exponential] = 110;

	arpg::damage_mods_full offense_full;
	for (auto& v : offense_full)
	{
		v.fill(100);
	}
	arpg::damage_also_dealt_as instant_extra = { 10, 15, 20, 0, 5 };
	arpg::damage_also_dealt_as dot_extra = { 20, 10, 0, 15, 5 };

	std::array<arpg::entity, 64> entities;
	for (auto& e : entities)
	{
		e = make_combat_entity();
		for (int p = 0; p < arpg::power_types; ++p)
		{
			e.powers[p].current = perten_from_percent(1000000);
			e.powers[p].excess = perten_from_percent(1000000);
		}
	}

	int64_t acc = 0;
	constexpr uint64_t dmg_ops = 200000;
	run_perf_median("apply_damage", dmg_ops, [&]()
	{
		for (uint64_t i = 0; i < dmg_ops; ++i)
		{
			arpg::entity& e = entities[i & 63];
			acc += e.apply_damage(0, 25, offense);
			e.powers[0].current = perten_from_percent(1000000);
			e.powers[1].current = perten_from_percent(1000000);
		}
	});

	constexpr uint64_t dmg_full_ops = 50000;
	run_perf_median("apply_damage_full", dmg_full_ops, [&]()
	{
		for (uint64_t i = 0; i < dmg_full_ops; ++i)
		{
			arpg::entity& e = entities[i & 63];
			acc += e.apply_damage_full((int)(i % arpg::max_effect_secs), 0, 50, offense_full, instant_extra, dot_extra);
			e.powers[0].current = perten_from_percent(1000000);
			e.powers[1].current = perten_from_percent(1000000);
		}
	});

	constexpr uint64_t dot_ops = 200000;
	run_perf_median("apply_damage_over_time", dot_ops, [&]()
	{
		for (uint64_t i = 0; i < dot_ops; ++i)
		{
			arpg::entity& e = entities[i & 63];
			e.apply_damage_over_time((int)(i % arpg::max_effect_secs), (int)(i % arpg::damage_types), 4, 15, offense);
		}
	});

	run_perf_median("apply_recover_effect", dot_ops, [&]()
	{
		for (uint64_t i = 0; i < dot_ops; ++i)
		{
			arpg::entity& e = entities[i & 63];
			e.apply_recover_effect((int)(i % arpg::max_effect_secs), (int)(i % arpg::power_types), 4, 10);
		}
	});

	constexpr uint64_t skill_ops = 500000;
	run_perf_median("try_start_skill", skill_ops, [&]()
	{
		for (uint64_t i = 0; i < skill_ops; ++i)
		{
			arpg::entity& e = entities[i & 63];
			acc += e.try_start_skill((int)(i % arpg::skill_slots));
			e.powers[0].current = perten_from_percent(1000000);
		}
	});

	constexpr uint64_t ui_ops = 500000;
	run_perf_median("power_bar", ui_ops, [&]()
	{
		uint32_t maximum = 0;
		uint32_t current = 0;
		uint32_t recovering = 0;
		uint32_t losing = 0;
		for (uint64_t i = 0; i < ui_ops; ++i)
		{
			entities[i & 63].power_bar((int)(i % arpg::power_types), maximum, current, recovering, losing);
			acc += maximum + current + recovering + losing;
		}
	});

	for (auto& e : entities)
	{
		e.slots[0].state = arpg::skill_state_cooldown;
		e.slots[0].value = perten_from_uint(3);
	}
	double dacc = 0.0;
	run_perf_median("skill_cooldown_visualized", ui_ops, [&]()
	{
		for (uint64_t i = 0; i < ui_ops; ++i)
		{
			dacc += entities[i & 63].skill_cooldown_visualized(0, 0.25);
		}
	});

	arpg::entity status_ent;
	const int status_idx = arpg::power_status_index(arpg::power_cost_modify, 0);
	for (int s = 0; s < 5; ++s)
	{
		status_ent.timed_status_increase(status_idx, 10 + s * 5, 1000);
	}
	constexpr uint64_t status_ops = 200000;
	run_perf_median("status_update_and_reapply", status_ops, [&]()
	{
		for (uint64_t i = 0; i < status_ops; ++i)
		{
			status_ent.status_update_and_reapply(status_idx);
			acc += status_ent.statuses[status_idx].value;
		}
	});

	arpg::entity idle_ent;
	constexpr uint64_t check_ops = 1000000;
	run_perf_median("inactive_candidate (true)", check_ops, [&]()
	{
		for (uint64_t i = 0; i < check_ops; ++i)
		{
			acc += idle_ent.inactive_candidate();
		}
	});

	constexpr uint64_t entity_count = 1000;
	constexpr uint64_t tick_rounds = 20;

	arpg::stats idle_stats;
	idle_stats.entities.resize(entity_count);
	run_perf_median("second_tick (idle)", entity_count * tick_rounds, [&]()
	{
		for (uint64_t t = 0; t < tick_rounds; ++t)
		{
			idle_stats.second_tick();
			for (arpg::entity* e : idle_stats.entities_with_events)
			{
				e->events.clear();
			}
			idle_stats.entities_with_events.clear();
		}
	});

	arpg::stats inactive_stats;
	inactive_stats.entities.resize(entity_count);
	for (auto& e : inactive_stats.entities)
	{
		e.active = false;
	}
	run_perf_median("second_tick (inactive)", entity_count * tick_rounds, [&]()
	{
		for (uint64_t t = 0; t < tick_rounds; ++t)
		{
			inactive_stats.second_tick();
		}
	});

	arpg::stats combat_stats;
	combat_stats.entities.resize(entity_count);
	for (uint64_t i = 0; i < entity_count; ++i)
	{
		arpg::entity& e = combat_stats.entities[i];
		e = make_combat_entity();
		e.apply_damage_over_time(0, 0, arpg::max_effect_secs, 5, offense);
		e.apply_recover_effect(0, 0, arpg::max_effect_secs, 4);
		e.timed_status_increase(status_idx, 15, 1000);
		e.try_start_skill(0);
	}
	run_perf_median("second_tick (combat)", entity_count * tick_rounds, [&]()
	{
		for (uint64_t t = 0; t < tick_rounds; ++t)
		{
			combat_stats.second_tick();
			for (arpg::entity* e : combat_stats.entities_with_events)
			{
				e->events.clear();
			}
			combat_stats.entities_with_events.clear();
		}
	});

	do_not_optimize(acc);
	do_not_optimize(dacc);
	return 0;
}
