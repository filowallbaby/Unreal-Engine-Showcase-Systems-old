#if WITH_DEV_AUTOMATION_TESTS

#include "Combat/MHComboSequence.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FMHQueuedComboTest,
    "Madhorse.Gameplay.Combo.QueuedAttack",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMHQueuedComboTest::RunTest(const FString& Parameters)
{
    FMHComboSequence Sequence(3);
    TestTrue("First attack starts", Sequence.RequestAttack(10.0, true, 0.8) == EMHAttackRequestResult::Started);
    TestTrue("Second attack queues", Sequence.RequestAttack(10.1, true, 0.8) == EMHAttackRequestResult::Queued);
    TestTrue("Queued attack continues", Sequence.FinishAttack(true, 10.4) == EMHAttackFinishResult::Continued);
    TestEqual("Combo index advances", Sequence.GetCurrentIndex(), 1);
    TestTrue("Continued attack remains active", Sequence.IsAttackActive());
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FMHComboWindowTest,
    "Madhorse.Gameplay.Combo.WindowInput",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMHComboWindowTest::RunTest(const FString& Parameters)
{
    FMHComboSequence Sequence(3);
    Sequence.RequestAttack(20.0, true, 0.8);
    TestTrue("Finishing opens a window", Sequence.FinishAttack(true, 20.4) == EMHAttackFinishResult::WindowOpened);
    TestTrue("Window is open", Sequence.IsWindowOpen());
    TestTrue("Input in the window starts", Sequence.RequestAttack(20.2, true, 0.8) == EMHAttackRequestResult::Started);
    TestEqual("Window input advances the combo", Sequence.GetCurrentIndex(), 1);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FMHComboExpiryTest,
    "Madhorse.Gameplay.Combo.WindowExpiry",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMHComboExpiryTest::RunTest(const FString& Parameters)
{
    FMHComboSequence Sequence(3);
    Sequence.RequestAttack(30.0, true, 0.8);
    Sequence.FinishAttack(true, 30.4);
    Sequence.ExpireWindow();
    TestFalse("Window closes", Sequence.IsWindowOpen());
    TestEqual("Combo resets", Sequence.GetCurrentIndex(), 0);
    TestTrue("Cooldown still applies", Sequence.RequestAttack(30.2, true, 0.8) == EMHAttackRequestResult::Rejected);
    TestTrue("Attack starts after cooldown", Sequence.RequestAttack(30.9, true, 0.8) == EMHAttackRequestResult::Started);
    return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FMHComboLimitTest,
    "Madhorse.Gameplay.Combo.MaximumLength",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMHComboLimitTest::RunTest(const FString& Parameters)
{
    FMHComboSequence Sequence(2);
    Sequence.RequestAttack(40.0, true, 0.8);
    Sequence.RequestAttack(40.1, true, 0.8);
    Sequence.FinishAttack(true, 40.4);
    TestEqual("Final combo index is reached", Sequence.GetCurrentIndex(), 1);
    TestTrue("Extra attack cannot queue", Sequence.RequestAttack(40.2, true, 0.8) == EMHAttackRequestResult::Rejected);
    TestTrue("Final attack resets", Sequence.FinishAttack(true, 40.8) == EMHAttackFinishResult::Reset);
    TestEqual("Index resets after final attack", Sequence.GetCurrentIndex(), 0);
    return true;
}

#endif
