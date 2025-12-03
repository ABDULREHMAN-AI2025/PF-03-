#include <stdio.h>

void calculateFuel(int fuel, int consumption, int regeneration, int solarBonus, int planet, int totalPlanets)
{
    if (fuel <= 0)
    {
        printf("Planet %d: Fuel Remaining = 0\n", planet);
        printf("Journey aborted due to fuel exhaustion.\n");
        return;
    }

    if (planet > totalPlanets)
    {
        printf("Journey completed successfully! Final Fuel Remaining = %d\n", fuel);
        return;
    }

    int currentFuel = fuel;

    currentFuel -= consumption;

    if (currentFuel <= 0)
    {
        printf("Planet %d: Fuel Remaining = 0\n", planet);
        printf("Journey aborted due to fuel exhaustion.\n");
        return;
    }

    currentFuel += regeneration;

    if (planet % 4 == 0)
    {
        currentFuel += solarBonus;
    }

    printf("Planet %d: Fuel Remaining = %d\n", planet, currentFuel);

    calculateFuel(currentFuel, consumption, regeneration, solarBonus, planet + 1, totalPlanets);
}

int main()
{
    int initialFuel = 100;
    int fixedConsumption = 15;
    int gravitationalRegeneration = 5;
    int solarBonus = 20;
    int totalPlanets = 6;
    int startingPlanet = 1;

    printf("--- Spacecraft Fuel Simulation ---\n");
    printf("Initial Fuel: %d\n", initialFuel);
    printf("Consumption per Stop: %d\n", fixedConsumption);
    printf("Regeneration per Stop: %d\n", gravitationalRegeneration);
    printf("Solar Bonus (every 4th stop): %d\n", solarBonus);
    printf("Total Planets: %d\n\n", totalPlanets);

    calculateFuel(initialFuel, fixedConsumption, gravitationalRegeneration, solarBonus, startingPlanet, totalPlanets);

    return 0;
}