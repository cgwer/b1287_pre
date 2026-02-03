#!/bin/bash
NAMESPACE="${1:-codebase_b1287_app}"
docker build -t "$NAMESPACE" .
