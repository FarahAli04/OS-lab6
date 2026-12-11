// ============================================================================
// CC373 Operating Systems - Lab 6: CPU Scheduling Policies
//
// Ownership key used in comments below:
//   [SHARED]    agree on this together before splitting up
//   [PERSON A]  heavier share
//   [PERSON B]  lighter share
//
// Also owned by Person B (not in this file): Makefile (must produce binary
// "lab6"), README, and running the diff tests against every provided case.
// ============================================================================

#include <algorithm>
#include <cstdio>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ============================================================================
// [SHARED] Common types and conventions
// ============================================================================

// One process as read from the input.
// Fields: name (char), arrival, service (policies 1-7), priority (policy 8)
struct Process {
};

// One requested policy, e.g. "2-4" -> id 2, param 4; "1" -> id 1, param -1
// Fields: id (1..8), param (quantum q for RR and Aging, -1 otherwise)
struct Policy {
};

// Everything parsed from stdin.
// Fields: traceMode, list of policies, lastInstant, list of processes
struct Input {
};

// CONVENTION: every algorithm returns a Timeline of size lastInstant.
//   timeline[t] = name of the process running during [t, t+1),
//                 or IDLE if nobody is running.
// Trace and stats output are both derived from this, so algorithms never
// print anything themselves.
typedef vector<char> Timeline;
const char IDLE = '\0';

// ============================================================================
// [PERSON A] Input / output  (the output must match the *-output.txt files
// character for character)
// ============================================================================

// Reads the whole input from stdin into an Input struct.
// Handles "trace"/"stats", the comma-separated policy list (including the
// "2-4" and "8-1" forms), last instant, process count, and process lines
// (third field is service time, or priority when policy 8 is requested).
Input parseInput();

// Display name for a policy line in the output, e.g. "FCFS", "RR-4", "FB-2i".
// Check the exact spelling against the expected output files.
string policyName(const Policy& p);

// Prints the trace visualization ('*' running, '.' ready) for one policy.
// See 01a-output.txt for the exact format.
void printTrace(const Policy& p, const vector<Process>& procs,
                const Timeline& tl, int lastInstant);

// Computes and prints the stats table (finish, turnaround, normalized
// turnaround, and means) for one policy. See 01b-output.txt for the format.
// Finish time can be derived from the timeline: last time unit a process ran,
// plus 1.
void printStats(const Policy& p, const vector<Process>& procs,
                const Timeline& tl, int lastInstant);

// Runs the right algorithm for a policy and returns its timeline.
Timeline runPolicy(const Policy& p, const Input& in);

// ============================================================================
// [PERSON B] Non-preemptive policies (all three share the same structure:
// when the CPU is free, pick the best ready process and run it to completion)
// ============================================================================

// 1. FCFS: run in order of arrival.
Timeline runFCFS(const vector<Process>& procs, int lastInstant);

// 3. SPN: among ready processes, pick the smallest service time.
// Decide a tie-break rule (e.g. earlier arrival) and check it against tests.
Timeline runSPN(const vector<Process>& procs, int lastInstant);

// 5. HRRN: among ready processes, pick the highest (waiting + service) / service.
Timeline runHRRN(const vector<Process>& procs, int lastInstant);

// ============================================================================
// [PERSON A] Preemptive / quantum-based policies
// ============================================================================

// 2. Round Robin with quantum q.
// Watch the tie case: a process arriving at the same instant a quantum
// expires. Match whatever order the expected outputs use.
Timeline runRR(const vector<Process>& procs, int lastInstant, int q);

// 4. SRT: at every time unit, run the ready process with the least remaining
// time (preempting if needed).
Timeline runSRT(const vector<Process>& procs, int lastInstant);

// 6 and 7. Feedback. Queue level i has quantum 1 when !exponential (FB-1),
// or 2^i when exponential (FB-2i).
Timeline runFeedback(const vector<Process>& procs, int lastInstant,
                     bool exponential);

// 8. Aging with quantum q. On each scheduling decision:
//   1) the current process's priority is reset to its initial priority
//   2) every ready (non-current) process's priority is increased by 1
//   3) pick the highest priority among all eligible processes
//      (round-robin among equals)
// The whole ready list is traversed each time, per the handout.
Timeline runAging(const vector<Process>& procs, int lastInstant, int q);

// ============================================================================
// [PERSON A] main
// ============================================================================

int main() {
}

// ============================================================================
// Stubs: fill in below. Each person keeps their own block together so
// merging is just copy-paste.
// ============================================================================

// ---------------------------- [PERSON A] ------------------------------------

Input parseInput() {
}

string policyName(const Policy& p) {
}

void printTrace(const Policy& p, const vector<Process>& procs,
                const Timeline& tl, int lastInstant) {
}

void printStats(const Policy& p, const vector<Process>& procs,
                const Timeline& tl, int lastInstant) {
}

Timeline runPolicy(const Policy& p, const Input& in) {
}

Timeline runRR(const vector<Process>& procs, int lastInstant, int q) {
}

Timeline runSRT(const vector<Process>& procs, int lastInstant) {
}

Timeline runFeedback(const vector<Process>& procs, int lastInstant,
                     bool exponential) {
}

Timeline runAging(const vector<Process>& procs, int lastInstant, int q) {
}

// ---------------------------- [PERSON B] ------------------------------------

Timeline runFCFS(const vector<Process>& procs, int lastInstant) {
}

Timeline runSPN(const vector<Process>& procs, int lastInstant) {
}

Timeline runHRRN(const vector<Process>& procs, int lastInstant) {
}
