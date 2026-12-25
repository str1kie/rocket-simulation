#include <iostream>
using namespace std;

class ThrustEngine {
protected:
	double FuelConsumptionRate; // Propellant consumption rate (kg/s)
	double ExhaustVelocity;     // Exhaust velocity (m/s)
	double exitPressure;        // Nozzle exit pressure (Pa)
	double atmosphericPressure; // Atmospheric pressure (Pa)
	double exitArea;            // Nozzle exit area (m^2)
public:
	ThrustEngine(double FuelConsumptionRate, double ExhaustVelocity, double exitPressure, double atmosphericPressure, double exitArea) {
		this->FuelConsumptionRate = FuelConsumptionRate;
		this->ExhaustVelocity = ExhaustVelocity;
		this->exitPressure = exitPressure;
		this->atmosphericPressure = atmosphericPressure;
		this->exitArea = exitArea;
	}
	double getFuelConsumptionRate() { return FuelConsumptionRate; }
	double getExhaustVelocity() { return ExhaustVelocity; }
	double getExitPressure() { return exitPressure; }
	double getAtmosphericPressure() { return atmosphericPressure; }
	double getExitArea() { return exitArea; }

	double getThrust() {
		return (FuelConsumptionRate * ExhaustVelocity) + ((exitPressure - atmosphericPressure) * exitArea);
	}
};

class ThrustEquation {
protected:
	double velocity;        // Current descent velocity (m/s, downward is positive)
	double mass;            // Current rocket mass (kg)
	double gravity;         // Gravitational acceleration (m/s^2)
	double DragCoefficient; // Drag coefficient
	double airDensity;      // Air density (kg/m^3)
	double referenceArea;   // Vehicle reference area (m^2)
	double timeStep = 0.01; // Time step dt (s)
public:
	ThrustEquation(double velocity, double mass, double gravity, double DragCoefficient, double airDensity, double referenceArea) {
		this->velocity = velocity;
		this->mass = mass;
		this->gravity = gravity;
		this->DragCoefficient = DragCoefficient;
		this->airDensity = airDensity;
		this->referenceArea = referenceArea;
	}

	void setVelocity(double v) { this->velocity = v; }
	void setMass(double m) { this->mass = m; }

	double getVelocity() { return velocity; }
	double getMass() { return mass; }
	double getGravity() { return gravity; }
	double getTimeStep() { return timeStep; }

	// Calculate the deceleration acceleration caused by aerodynamic drag
	double getDragAcceleration() {
		double dragForce = 0.5 * DragCoefficient * airDensity * referenceArea * velocity * velocity;
		return dragForce / mass;
	}
};

int main() {
	double movement = 0.0;
	double fuelConsumed = 0.0;

	// 1. ThrustEngine inputs
	double FuelConsumptionRate = 0.0, ExhaustVelocity = 0.0, exitPressure = 0.0, atmosphericPressure = 0.0, exitArea = 0.0;
	cout << "Enter Fuel Consumption Rate (kg/s), Exhaust Velocity (m/s), Exit Pressure (Pa), Atmospheric Pressure (Pa), Exit Area (m^2): ";
	cin >> FuelConsumptionRate >> ExhaustVelocity >> exitPressure >> atmosphericPressure >> exitArea;

	ThrustEngine engine(FuelConsumptionRate, ExhaustVelocity, exitPressure, atmosphericPressure, exitArea);

	// 2. ThrustEquation inputs (the third value is gravitational acceleration)
	double velocity = 0.0, mass = 0.0, gravity = 0.0, DragCoefficient = 0.0, airDensity = 0.0, referenceArea = 0.0;
	cout << "Enter Initial Velocity (m/s), Mass (kg), Gravity (m/s^2), Drag Coefficient, Air Density (kg/m^3), Reference Area (m^2): ";
	cin >> velocity >> mass >> gravity >> DragCoefficient >> airDensity >> referenceArea;

	ThrustEquation equation(velocity, mass, gravity, DragCoefficient, airDensity, referenceArea);

	double currentTime = 0.0;
	double dt = equation.getTimeStep();

	// Run the reverse-thrust deceleration simulation while descent velocity remains positive
	while (equation.getVelocity() > 0.0) {
		double currentMass = equation.getMass();
		double currentVel = equation.getVelocity();

		movement += currentVel * dt;
		fuelConsumed += engine.getFuelConsumptionRate() * dt;
		// Net acceleration = gravity (+) - drag deceleration (-) - reverse-thrust deceleration (-)
		double thrustAcc = engine.getThrust() / currentMass;
		double dragAcc = equation.getDragAcceleration();
		double netAcceleration = equation.getGravity() - dragAcc - thrustAcc;

		// Calculate the velocity and mass for the next frame
		double nextVel = currentVel + netAcceleration * dt;
		double nextMass = currentMass - engine.getFuelConsumptionRate() * dt;

		// Prevent the mass from becoming zero or negative
		if (nextMass <= 0.0) {
			cout << "Fuel and vehicle mass have been depleted!" << endl;
			break;
		}

		equation.setVelocity(nextVel);
		equation.setMass(nextMass);
		currentTime += dt;

		cout << "Time: " << currentTime << " s | Velocity: " << equation.getVelocity()
			<< " m/s | Net Acc: " << netAcceleration << " m/s^2 | Mass: " << equation.getMass() << " kg\n";
	}

	cout << "Deceleration complete! Total elapsed time: " << currentTime << " s" << endl;
	cout << "Total distance traveled during deceleration: " << movement << " m" << endl;
	cout << "Total fuel consumed during deceleration: " << fuelConsumed << " kg" << endl;
	return 0;
}
