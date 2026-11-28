#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <string>
#include <sstream>
#include <cmath>
#include <limits>

using namespace std;

// =====================================
// 1. Simulation settings
// =====================================

const int MAX_DOSES = 100;
const double EPSILON = 1e-9;

// =====================================
// 2. Terminal colors and display
// =====================================

const string RESET = "\033[0m";
const string CYAN = "\033[96m";
const string PURPLE = "\033[95m";
const string GREEN = "\033[92m";
const string YELLOW = "\033[93m";
const string RED = "\033[91m";
const string BLUE = "\033[94m";
const string BOLD = "\033[1m";

void showHeader()
{
    cout << CYAN << BOLD;
    cout << R"(
 ____  _   _    _    ____  __  __    _      ____ ___  ____  _____
|  _ \| | | |  / \  |  _ \|  \/  |  / \    / ___/ _ \|  _ \| ____|
| |_) | |_| | / _ \ | |_) | |\/| | / _ \  | |  | | | | |_) |  _|
|  __/|  _  |/ ___ \|  __/| |  | |/ ___ \ | |__| |_| |  _ <| |___
|_|   |_| |_/_/   \_\_|   |_|  |_/_/   \_\ \____\___/|_| \_\_____|
)";
    cout << RESET;
    cout << PURPLE << "          ADVANCED PHARMACOKINETIC SIMULATION ENGINE" << RESET << "\n";
    cout << BLUE << "          CPE GROUP PROJECT | FORWARD EULER MODEL" << RESET << "\n\n";
    cout << GREEN << "  [ SYSTEM READY ]  Configure your simulation below.\n" << RESET;
    cout << "  -------------------------------------------------------------\n\n";
}

// =====================================
// 3. Read and validate user input
// =====================================

double readNumber(const string& prompt, double minimum, double maximum)
{
    double value;

    while (true)
    {
        cout << CYAN << prompt << RESET;
        string line;
        getline(cin, line);

        stringstream input(line);

        if (input >> value)
        {
            input >> ws;
            if (input.eof() && isfinite(value) &&
                value >= minimum && value <= maximum)
            {
                return value;
            }
        }

        cout << RED << "  Invalid input. Enter a number between "
             << minimum << " and " << maximum << ".\n" << RESET;
    }
}

int readInteger(const string& prompt, int minimum, int maximum)
{
    int value;

    while (true)
    {
        cout << CYAN << prompt << RESET;
        string line;
        getline(cin, line);

        stringstream input(line);

        if (input >> value)
        {
            input >> ws;
            if (input.eof() && value >= minimum && value <= maximum)
            {
                return value;
            }
        }

        cout << RED << "  Invalid input. Enter a whole number between "
             << minimum << " and " << maximum << ".\n" << RESET;
    }
}

string readMedication()
{
    string medication;

    while (true)
    {
        cout << CYAN << "  Medication name: " << RESET;
        getline(cin, medication);

        if (!medication.empty() &&
            medication.find(',') == string::npos &&
            medication.find('\n') == string::npos &&
            medication.find('\r') == string::npos)
        {
            return medication;
        }

        cout << RED << "  Enter a non-empty name without commas.\n" << RESET;
    }
}

// =====================================
// 4. Sort doses by administration time
// =====================================

void sortDoses(double doseTimes[], double doseAmounts[], int numberOfDoses)
{
    for (int i = 0; i < numberOfDoses - 1; i++)
    {
        for (int j = 0; j < numberOfDoses - 1 - i; j++)
        {
            if (doseTimes[j] > doseTimes[j + 1])
            {
                double temp = doseTimes[j];
                doseTimes[j] = doseTimes[j + 1];
                doseTimes[j + 1] = temp;

                temp = doseAmounts[j];
                doseAmounts[j] = doseAmounts[j + 1];
                doseAmounts[j + 1] = temp;
            }
        }
    }
}

// =====================================
// 5. Run the Forward Euler simulation
// =====================================

bool simulate(
    double doseTimes[],
    double doseAmounts[],
    int numberOfDoses,
    const string& medication,
    double minTherapeutic,
    double maxTherapeutic,
    double ka,
    double ke,
    double Vd,
    double dt,
    double totalTime
)
{
    double gut = 0.0;
    double blood = 0.0;
    double time = 0.0;
    int doseIndex = 0;

    ofstream file("results.csv");

    if (!file.is_open())
    {
        cout << RED << "  ERROR: Could not create results.csv\n" << RESET;
        return false;
    }

    file << "Time,Gut,Blood,Concentration,Dose,Medication,"
         << "MinTherapeutic,MaxTherapeutic,Ka,Ke,Vd,Dt,TotalTime\n";

    file << fixed << setprecision(8);

    while (true)
    {
        double administeredDose = 0.0;

        // Administer every dose scheduled at the current time.
        while (doseIndex < numberOfDoses &&
               doseTimes[doseIndex] <= time + EPSILON)
        {
            gut += doseAmounts[doseIndex];
            administeredDose += doseAmounts[doseIndex];
            doseIndex++;
        }

        double concentration = blood / Vd;

        file << time << ","
             << gut << ","
             << blood << ","
             << concentration << ","
             << administeredDose << ","
             << medication << ","
             << minTherapeutic << ","
             << maxTherapeutic << ","
             << ka << ","
             << ke << ","
             << Vd << ","
             << dt << ","
             << totalTime << "\n";

        if (time >= totalTime - EPSILON)
        {
            break;
        }

        double nextTime = (time + dt < totalTime)
                        ? time + dt : totalTime;

        // Stop exactly at the next dose time so the dose is not delayed.
        if (doseIndex < numberOfDoses &&
            doseTimes[doseIndex] < nextTime - EPSILON)
        {
            nextTime = doseTimes[doseIndex];
        }

        double step = nextTime - time;
        double oldGut = gut;
        double oldBlood = blood;

        // Formula 1: change in the amount of drug in the gut.
        gut = oldGut + step * (-ka * oldGut);

        // Formula 2: change in the amount of drug in the bloodstream.
        blood = oldBlood + step * (ka * oldGut - ke * oldBlood);

        time = nextTime;
    }

    file.close();
    return true;
}

// =====================================
// 6. Main program
// =====================================

int main()
{
    showHeader();

    cout << BOLD << YELLOW << "  [01] MEDICATION CONFIGURATION\n" << RESET;
    string medication = readMedication();

    cout << "\n" << BOLD << YELLOW << "  [02] SIMULATION PARAMETERS\n" << RESET;

    double totalTime = readNumber("  Simulation duration (hours): ", 0.1, 10000.0);
    double dt = readNumber("  Time step (hours, e.g. 0.1): ", 0.001, 1.0);
    double ka = readNumber("  Absorption rate Ka (per hour): ", 0.000001, 100.0);
    double ke = readNumber("  Elimination rate Ke (per hour): ", 0.000001, 100.0);
    double Vd = readNumber("  Volume of distribution Vd (L): ", 0.000001, 1000000.0);

    cout << "\n" << BOLD << YELLOW << "  [03] THERAPEUTIC CONCENTRATION RANGE\n" << RESET;

    double minTherapeutic = readNumber(
        "  Minimum concentration (mg/L): ", 0.0, 1000000.0
    );

    double maxTherapeutic = readNumber(
        "  Maximum concentration (mg/L): ", minTherapeutic + 0.000001, 1000000.0
    );

    cout << "\n" << BOLD << YELLOW << "  [04] DOSE SCHEDULE\n" << RESET;

    cout << "  Maximum supported doses: " << MAX_DOSES << "\n";
    int numberOfDoses = readInteger("  Number of doses: ", 1, MAX_DOSES);

    double doseTimes[MAX_DOSES];
    double doseAmounts[MAX_DOSES];

    for (int i = 0; i < numberOfDoses; i++)
    {
        cout << "\n" << PURPLE << "  DOSE " << i + 1 << RESET << "\n";

        doseAmounts[i] = readNumber("  Dose amount (mg): ", 0.000001, 100000000.0);
        doseTimes[i] = readNumber(
            "  Administration time (hours): ", 0.0, totalTime
        );
    }

    sortDoses(doseTimes, doseAmounts, numberOfDoses);

    cout << "\n" << BOLD << YELLOW << "  [05] SIMULATION REVIEW\n" << RESET;
    cout << "  Medication       : " << medication << "\n";
    cout << "  Duration         : " << totalTime << " hours\n";
    cout << "  Time step        : " << dt << " hours\n";
    cout << "  Ka / Ke           : " << ka << " / " << ke << "\n";
    cout << "  Distribution Vd  : " << Vd << " L\n";
    cout << "  Therapeutic range: " << minTherapeutic << " - "
         << maxTherapeutic << " mg/L\n";
    cout << "  Number of doses  : " << numberOfDoses << "\n";

    cout << "\n  Sorted dose schedule:\n";
    for (int i = 0; i < numberOfDoses; i++)
    {
        cout << "    Dose " << i + 1 << ": "
             << doseAmounts[i] << " mg at hour "
             << doseTimes[i] << "\n";
    }

    cout << "\n" << GREEN << "  Press ENTER to start the simulation..." << RESET;
    string confirmation;
    getline(cin, confirmation);

    cout << "\n" << CYAN << "  [ ENGINE ] Running Forward Euler simulation..." << RESET << "\n";

    if (!simulate(
        doseTimes, doseAmounts, numberOfDoses, medication,
        minTherapeutic, maxTherapeutic, ka, ke, Vd, dt, totalTime
    ))
    {
        return 1;
    }

    cout << GREEN << BOLD << "  [ COMPLETE ] Simulation data saved to results.csv\n" << RESET;

    // Prefer the project's virtual environment when it exists.
    int result = system(
        "if [ -x \"venv/bin/python\" ]; then "
        "venv/bin/python plot_results.py; "
        "else python3 plot_results.py; fi"
    );

    if (result != 0)
    {
        cout << RED << "  Python analysis could not run. "
             << "Check that Plotly is installed.\n" << RESET;
        return 1;
    }

    cout << GREEN << "\n  All outputs have been generated.\n" << RESET;
    return 0;
}
