#pragma once
#include <string>

class Robot;
enum class StatusKind { Slow, Overload, Burn, Shield, AttackBoost, ItemPickup };

class Status;

class MergeableStatus
{
public:
	virtual ~MergeableStatus() = default;
	virtual bool merge(const Status& other) = 0;
};

class TurnEndEffect
{
public:
	virtual ~TurnEndEffect() = default;
	virtual void onTurnEnd(Robot& robot) = 0;
};

class MovementBlocker
{
public:
	virtual ~MovementBlocker() = default;
	virtual bool preventsMovement() const = 0;
};

class AbilityBlocker
{
public:
	virtual ~AbilityBlocker() = default;
	virtual bool preventsAbility() = 0;
};

class DamageAbsorber
{
public:
	virtual ~DamageAbsorber() = default;
	virtual int absorbDamage(int damage) = 0;
};

class AttackModifier
{
public:
	virtual ~AttackModifier() = default;
	virtual int attackBonus() const = 0;
};

class DamageSource
{
public:
	virtual ~DamageSource() = default;
	virtual bool creditsPlayer() const = 0;
};

// Non-owning views into the status. Use only while the status is alive.
struct StatusEffects
{
	MergeableStatus* merging = nullptr;
	TurnEndEffect* turnEnd = nullptr;
	MovementBlocker* movement = nullptr;
	AbilityBlocker* ability = nullptr;
	DamageAbsorber* shield = nullptr;
	AttackModifier* attack = nullptr;
	DamageSource* source = nullptr;
};

class Status
{
public:
	virtual ~Status() = 0;
	virtual StatusKind kind() const = 0;
	virtual std::string describe() const = 0;
	virtual StatusEffects effects() = 0;
	virtual bool isExpired() const = 0;
};
