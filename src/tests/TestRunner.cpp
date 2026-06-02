#include <iostream>

void runBusTests();
void runMoveValidatorTests();
void runGameStateTests();
void runScoreCalculatorTests();
void runCollisionTests();
void runMoveValidatorBlockedTests();
void runPlatformTests();

int main()
{
    runBusTests();

    runCollisionTests();

    runMoveValidatorBlockedTests();

    runMoveValidatorTests();

    runGameStateTests();

    runScoreCalculatorTests();

    runPlatformTests();

    std::cout
        << "All tests passed\n";

    return 0;
}