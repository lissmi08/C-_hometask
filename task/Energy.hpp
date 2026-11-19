class EnergyConsumer {
    public:
        double energy;
        virtual double dailyEnergy() = 0;
        EnergyConsumer(double energy_user);
        virtual ~EnergyConsumer() = default;
};