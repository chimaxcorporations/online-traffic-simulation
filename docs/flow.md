# Option B Flow (Online Coupling)

At each tick:
1) ns-3 calls TraCI simulationStep()
2) query vehicle list + states
3) create/remove nodes as needed
4) update mobility models
5) run comms + log Tx/Rx outcomes
