#include "ns3/core-module.h"
#include "ns3/command-line.h"

// Prefer include via installed header path once your module exports it,
// but this works for scratch builds.
#include "../contrib/sumo-per/helper/sumo-per-helper.h"

#include <iostream>

using namespace ns3;

int
main(int argc, char** argv)
{
  std::string sumocfg = "";
  bool gui = false;

  // New CLI knobs
  double trafficStart = 0.0;
  uint32_t maxVehicles = 50;
  bool fullMeshUnicast = false;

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

  // Add missing options to CLI help
  cmd.AddValue("trafficStart", "Traffic start time (s)", trafficStart);
  cmd.AddValue("maxVehicles", "Maximum number of vehicles/nodes", maxVehicles);
  cmd.AddValue("fullMeshUnicast", "Enable full-mesh unicast traffic", fullMeshUnicast);

  cmd.Parse(argc, argv);

  // IMPORTANT: copy parsed values into cfg
  cfg.trafficStartSec = trafficStart;
  cfg.maxVehicles = maxVehicles;
  cfg.fullMeshUnicast = fullMeshUnicast;

  if (sumocfg.empty())
    {
      std::cerr << "[sumo-per] NOTE: --sumocfg not provided. Running in no-SUMO mode.\n";
    }

  SumoPerHelper helper(cfg);
  helper.Run(sumocfg, gui);

  std::cout << "[sumo-per] Done. Dataset: " << cfg.outCsv << "\n";
  return 0;
}

