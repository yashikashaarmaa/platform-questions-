int distanceTraveled(int mainTank, int additionalTank) {
    int totalFuelUsed = 0;

    while (mainTank > 0) {
        if (mainTank >= 5) {
            mainTank -= 5;
            totalFuelUsed += 5;
            if (additionalTank > 0) {
                additionalTank--;
                mainTank++;
            }
        } else {
            totalFuelUsed += mainTank;
            mainTank = 0;
        }
    }

    return totalFuelUsed * 10;
}