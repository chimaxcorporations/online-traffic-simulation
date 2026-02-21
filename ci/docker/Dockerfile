# Placeholder Dockerfile.
# Install SUMO + ns-3 toolchain as needed for CI reproducibility.
FROM ubuntu:22.04
RUN apt-get update && apt-get install -y \
    ca-certificates git build-essential python3 python3-pip \
 && rm -rf /var/lib/apt/lists/*
