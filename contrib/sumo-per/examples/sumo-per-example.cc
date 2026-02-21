#include "ns3/core-module.h"
#include "ns3/command-line.h"
#include "sumo-per-helper.h"
#include <iostream>

using namespace ns3;

int main(int argc, char** argv)
{
  std::string sumocfg = "";
  bool gui = false;

  SumoPerHelper::Config cfg;
  cfg.stepSec = 0.1;
  cfg.windowSec = 1.0;
  cfg.simEndSec = 60.0;
  cfg.outCsv = "per_dataset.csv";
  cfg.beaconIntervalSec = 0.1;
  cfg.beaconSizeBytes = 300;

  CommandLine cmd(__FILE__);
  cmd.AddValue("sumocfg", "Path to SUMO .sumocfg file", sumocfg);
  cmd.AddValue("gui", "Run SUMO GUI (if libsumo enabled)", gui);
  cmd.AddValue("step", "Coupling step size (s)", cfg.stepSec);
  cmd.AddValue("window", "Dataset aggregation window (s)", cfg.windowSec);
  cmd.AddValue("simEnd", "Simulation end time (s)", cfg.simEndSec);
  cmd.AddValue("out", "Output CSV path", cfg.outCsv);
  cmd.AddValue("beaconInterval", "UDP beacon interval (s)", cfg.beaconIntervalSec);
  cmd.AddValue("beaconSize", "UDP beacon packet size (bytes)", cfg.beaconSizeBytes);
  cmd.Parse(argc, argv);

  if (sumocfg.empty())
    {
      std::cerr << "[sumo-per] NOTE: --sumocfg not provided. Running in no-SUMO mode.\n";
    }

  SumoPerHelper helper(cfg);
  helper.Run(sumocfg, gui);

  std::cout << "[sumo-per] Done. Dataset: " << cfg.outCsv << "\n";
  return 0;
}
