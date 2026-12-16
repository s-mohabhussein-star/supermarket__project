#include <iostream>
#include <string>
using namespace std;

#include "Simulation/SimulationEngine.h"

int main()
{
    string inputFile, outputFile;
    char mode;

    cout << "Supermarket Rush" << endl;
    cout << "Input file name: ";
    cin >> inputFile;
    cout << "Output file name: ";
    cin >> outputFile;
    cout << "Mode - (S)ilent or (I)nteractive: ";
    cin >> mode;
    bool interactive = (mode == 'I' || mode == 'i');
    cin.ignore(10000, '\n');          // so that "press Enter" waits for a real Enter

    SimulationEngine engine;
    if (!engine.LoadInput(inputFile)) return 1;

    // ---------------- Main time-step loop ----------------
    // One iteration = one time step. Engine.Step(t) runs the 5 steps of the PDF in order:
    //   1. finish services   2. end breaks / open counters   3. execute events
    //   4. automatic escalation   5. assign counters (Express customers first)
    int t = 0;
    while (true)
    {
        engine.Step(t);

        if (interactive)
            engine.ShowSnapshot(t);       // print the system, wait for Enter

        // Terminate when all events are executed and nobody is waiting or in service.
        if (engine.IsFinished())
            break;

        t++;
    }

    if (!engine.WriteOutput(outputFile)) return 1;
    cout << "Simulation finished at t=" << t << ". Output written to " << outputFile << endl;
    return 0;
}