#pragma once
// =====================================================================
// Utilities.h -- simulation constants read from the input file
// =====================================================================
// Kept in one struct and passed by reference, because global
// variables are not allowed in the project.

struct Utilities {
    int PAY   = 0; // payment duration
    int BAG   = 0; // bagging duration
    int PE    = 0; // per-item duration at an Express counter
    int PS    = 0; // per-item duration at a Standard counter
    int AutoE = 0; // max waiting time before a Regular customer is auto-escalated
};
