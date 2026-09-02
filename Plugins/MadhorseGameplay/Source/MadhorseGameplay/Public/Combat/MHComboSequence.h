#pragma once

#include "CoreMinimal.h"

enum class EMHAttackRequestResult : uint8
{
    Rejected,
    Started,
    Queued
};

enum class EMHAttackFinishResult : uint8
{
    Ignored,
    Continued,
    WindowOpened,
    Reset
};

class MADHORSEGAMEPLAY_API FMHComboSequence
{
public:
    explicit FMHComboSequence(int32 InComboCount = 3);

    void Configure(int32 InComboCount);
    EMHAttackRequestResult RequestAttack(double TimeSeconds, bool bCanAttack, double CooldownSeconds);
    EMHAttackFinishResult FinishAttack(bool bCanContinueImmediately, double TimeSeconds);
    void ExpireWindow();
    void Reset();

    int32 GetCurrentIndex() const;
    bool IsAttackActive() const;
    bool IsAttackQueued() const;
    bool IsWindowOpen() const;

private:
    int32 ComboCount = 3;
    int32 CurrentIndex = 0;
    double LastAttackStartedAt = -1.0;
    bool bAttackActive = false;
    bool bAttackQueued = false;
    bool bWindowOpen = false;
};
