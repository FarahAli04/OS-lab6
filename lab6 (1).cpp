#include <algorithm>
#include <cstdio>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <vector>
#include <functional>

using namespace std;
// One process as read from the input.
// Fields: name (char), arrival, service (policies 1-7), priority (policy 8)
struct Process
{
    char Pname;
    int arrivalTime;
    int servicePolicyNumber;
    int priority;
};

// One requested policy, e.g. "2-4" -> id 2, param 4; "1" -> id 1, param -1
// Fields: id (1..8), param (quantum q for RR and Aging, -1 otherwise)
struct Policy
{
    int policyId;
    int params;
};

// Everything parsed from stdin.
// Fields: traceMode, list of policies, lastInstant, list of processes
struct Input
{
    int tracingMode;
    vector<Policy> policies;
    int lastInstant;
    vector<Process> procs;
};

// CONVENTION: every algorithm returns a Timeline of size lastInstant.
//   timeline[t] = name of the process running during [t, t+1),
//                 or IDLE if nobody is running.
// Trace and stats output are both derived from this, so algorithms never
// print anything themselves.
typedef vector<char> Timeline;
const char IDLE = '\0';

string readInputLine()
{
    string line;
    getline(cin, line);
    while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
        line.pop_back();
    return line;
}

vector<string> splitString(const string &s, char separator)
{
    vector<string> parts;
    string current;
    for (char ch : s)
    {
        if (ch == separator)
        {
            parts.push_back(current);
            current = "";
        }
        else
        {
            current += ch;
        }
    }
    parts.push_back(current); // last piece, after the loop
    return parts;
}

Input parseInput()
{
    Input input;
    // Read the first line to determine tracing mode
    string line = readInputLine();
    input.tracingMode = (line == "trace");
    // Read the second line to get the list of policies
    line = readInputLine();
    vector<string> tokens = splitString(line, ',');
    for (const string &token : tokens)
    {
        vector<string> policyParts = splitString(token, '-');
        Policy policy;
        policy.policyId = stoi(policyParts[0]);
        if (policyParts.size() > 1)
        {
            policy.params = stoi(policyParts[1]);
        }
        else
        {
            policy.params = -1; // No parameter
        }
        input.policies.push_back(policy);
    }
    // read the third line to get the last instant
    input.lastInstant = stoi(readInputLine());
    int n = stoi(readInputLine()); // Read the number of processes
    // Read the remaining lines to get the list of processes
    for (int i = 0; i < n; i++)
    {
        vector<string> f = splitString(readInputLine(), ',');
        Process process;
        process.Pname = f[0][0];
        process.arrivalTime = stoi(f[1]);
        process.servicePolicyNumber = stoi(f[2]);
        process.priority = stoi(f[2]); // same number, used only by policy 8
        input.procs.push_back(process);
    }
    return input;
}

// Display name for a policy line in the output, e.g. "FCFS", "RR-4", "FB-2i".
// Check the exact spelling against the expected output files.
string policyName(const Policy &p)
{
    switch (p.policyId)
    {
    case 1:
        return "FCFS";
    case 2:
        return "RR-" + to_string(p.params);
    case 3:
        return "SPN";
    case 4:
        return "SRT";
    case 5:
        return "HRRN";
    case 6:
        return "FB-1";
    case 7:
        return "FB-2i";
    case 8:
        return "Aging";
    }
    return "";
}

void printTrace(const Policy &p, const vector<Process> &procs,
                const Timeline &tl, int lastInstant)
{
    printf("%-6s", policyName(p).c_str());
    for (int t = 0; t <= lastInstant; t++)
        printf("%d ", t % 10);
    printf("\n");

    for (int i = 0; i < 6 + 2 * (lastInstant + 1); i++)
        printf("-");
    printf("\n");

    for (const Process &pr : procs)
    {
        printf("%-6c", pr.Pname);
        int ran = 0; // ticks this process has run so far
        for (int t = 0; t < lastInstant; t++)
        {
            char c = ' ';
            if (tl[t] == pr.Pname)
                c = '*';
            else if (t >= pr.arrivalTime &&
                     (p.policyId == 8 || ran < pr.servicePolicyNumber))
                c = '.';
            if (tl[t] == pr.Pname)
                ran++;
            printf("|%c", c);
        }
        printf("| \n");
    }

    for (int i = 0; i < 6 + 2 * (lastInstant + 1); i++)
        printf("-");
    printf("\n\n");
}

// Computes and prints the stats table (finish, turnaround, normalized
// turnaround, and means) for one policy. See 01b-output.txt for the format.
// Finish time can be derived from the timeline: last time unit a process ran,
// plus 1.
void printStats(const Policy &p, const vector<Process> &procs,
                const Timeline &tl, int lastInstant)
{
    int n = procs.size();
    vector<int> finish(n, 0), turnaround(n);
    vector<double> norm(n);
    double sumTurn = 0, sumNorm = 0;

    for (int i = 0; i < n; i++)
    {
        for (int t = 0; t < lastInstant; t++)
            if (tl[t] == procs[i].Pname)
                finish[i] = t + 1;                 // keeps the last tick it ran, plus 1

        turnaround[i] = finish[i] - procs[i].arrivalTime;
        norm[i] = (double)turnaround[i] / procs[i].servicePolicyNumber;

        sumTurn += turnaround[i];
        sumNorm += norm[i];
    }

    printf("%s\n", policyName(p).c_str());

    printf("%-11s|", "Process");
    for (int i = 0; i < n; i++) printf("  %c  |", procs[i].Pname);
    printf("\n");

    printf("%-11s|", "Arrival");
    for (int i = 0; i < n; i++) printf(" %2d  |", procs[i].arrivalTime);
    printf("\n");

    printf("%-11s|", "Service");
    for (int i = 0; i < n; i++) printf(" %2d  |", procs[i].servicePolicyNumber);
    printf(" Mean|\n");

    printf("%-11s|", "Finish");
    for (int i = 0; i < n; i++) printf(" %2d  |", finish[i]);
    printf("-----|\n");

    printf("%-11s|", "Turnaround");
    for (int i = 0; i < n; i++) printf(" %2d  |", turnaround[i]);
    printf("%5.2f|\n", sumTurn / n);

    printf("%-11s|", "NormTurn");
    for (int i = 0; i < n; i++) printf("%5.2f|", norm[i]);
    printf("%5.2f|\n", sumNorm / n);

    printf("\n");
}


// ============================================================================
// [PERSON B] Non-preemptive policies (all three share the same structure:
// when the CPU is free, pick the best ready process and run it to completion)
// ============================================================================


// as the three upcoming fns share the same structure, we can factor out the common code into this aux fn.
typedef function<bool(const Process &, const Process &, int)> BetterFn;

Timeline runPolicyAUX(const vector<Process> &procs, int lastInstant,
                   BetterFn better) {
  Timeline t1(lastInstant, IDLE);
  int n = procs.size();
  vector<bool> finished(n, false); // to know if a process is finished or not
  int t = 0;
  while (t < lastInstant) {
    int bestPro = -1;
    for (int i = 0; i < n; i++) {
      if (finished[i] || procs[i].arrivalTime > t)
        continue;
      if (bestPro == -1 || better(procs[i], procs[bestPro], t)) {
        bestPro = i;
      }
    }

    if (bestPro == -1) {
      t++;
      continue;
    }

    for (int j = 0; j < procs[bestPro].servicePolicyNumber && t < lastInstant;
         j++)
      t1[t++] = procs[bestPro].Pname;
    finished[bestPro] = true;
  }
    return t1;
}

// 1. FCFS: run in order of arrival.
Timeline runFCFS(const vector<Process> &procs, int lastInstant){
    return runPolicyAUX (procs, lastInstant, [](const Process &a, const Process &b, int t) {
        return a.arrivalTime < b.arrivalTime;
    });
}

// 3. SPN: among ready processes, pick the smallest service time.
// tie break: first arrival
Timeline runSPN(const vector<Process> &procs, int lastInstant){
    return runPolicyAUX( procs, lastInstant, [](const Process &a, const Process &b, int t) {
        if (a.servicePolicyNumber != b.servicePolicyNumber){
            return a.servicePolicyNumber < b.servicePolicyNumber;
        }
        return a.arrivalTime < b.arrivalTime;
    });
}

// 5. HRRN: among ready processes, pick the highest (waiting + service) /
// service.
Timeline runHRRN(const vector<Process> &procs, int lastInstant){
    return runPolicyAUX (procs, lastInstant, [](const Process &a , const Process &b, int t){
        long long ratioA = (long long)(t- a.arrivalTime + a.servicePolicyNumber)* b.servicePolicyNumber;
        long long ratioB =(long long)(t- b.arrivalTime + b.servicePolicyNumber) * a.servicePolicyNumber;
        if (ratioA != ratioB)
            return ratioA > ratioB;
        return a.arrivalTime < b.arrivalTime;
    });
}

// ============================================================================
// [PERSON A] Preemptive / quantum-based policies
// ============================================================================

// 2. Round Robin with quantum q.
// Watch the tie case: a process arriving at the same instant a quantum
// expires. Match whatever order the expected outputs use.
Timeline runRR(const vector<Process> &procs, int lastInstant, int q){
    Timeline t1(lastInstant,IDLE);
    int size = procs.size();
    vector<int> remainingTicks(size);
    for (int i = 0 ; i < size ; i ++){
        remainingTicks[i] = procs[i].servicePolicyNumber;
    }
    queue<int> readyQueue;
    int currentnlyRunningProcess = -1;
    int quantumLeft = 0;
       for (int j = 0; j < lastInstant; j++)
    {
        for (int i = 0; i < size; i++)
        {
            if (procs[i].arrivalTime == j)
            {
                readyQueue.push(i);
            }
        }                                 
        if (currentnlyRunningProcess != -1 && remainingTicks[currentnlyRunningProcess] == 0)
        {
            currentnlyRunningProcess = -1;
        }
        else if (currentnlyRunningProcess != -1 && quantumLeft == 0)
        {
            readyQueue.push(currentnlyRunningProcess);
            currentnlyRunningProcess = -1;
        }
        if (currentnlyRunningProcess == -1 && !readyQueue.empty())
        {
            currentnlyRunningProcess = readyQueue.front();
            readyQueue.pop();
            quantumLeft = q;
        }
        if (currentnlyRunningProcess != -1)
        {
            t1[j] = procs[currentnlyRunningProcess].Pname;
            remainingTicks[currentnlyRunningProcess]--;
            quantumLeft--;
        }
    }
    return t1;
}

// 4. SRT: at every time unit, run the ready process with the least remaining
// time (preempting if needed).
Timeline runSRT(const vector<Process> &procs, int lastInstant){
    Timeline t1(lastInstant,IDLE);
    int size = procs.size();
    vector<int> remaining(size);
    for(int i =0 ; i < size ; i++){
        remaining[i] = procs[i].servicePolicyNumber;
    }
    for(int j = 0 ; j < lastInstant ; j ++){
        int bestProcess = -1;
        for (int i = 0; i < size; i++)
        {
            // only processes that have arrived and still need time
            if (procs[i].arrivalTime <= j && remaining[i] > 0)
            {
                if (bestProcess == -1 ||
                    remaining[i] < remaining[bestProcess] ||
                    (remaining[i] == remaining[bestProcess] &&
                     procs[i].arrivalTime < procs[bestProcess].arrivalTime))
                {
                    bestProcess = i;
                }
            }
        }
         if (bestProcess != -1)     
        {
            t1[j] = procs[bestProcess].Pname;
            remaining[bestProcess]--;
        }
    }
    return t1;
}


// 6 and 7. Feedback. Queue level i has quantum 1 when !exponential (FB-1),
// or 2^i when exponential (FB-2i).
Timeline runFeedback(const vector<Process> &procs, int lastInstant,
    bool exponential);
    
    // 8. Aging with quantum q. On each scheduling decision:
    //   1) the current process's priority is reset to its initial priority
    //   2) every ready (non-current) process's priority is increased by 1
    //   3) pick the highest priority among all eligible processes
    //      (round-robin among equals)
    // The whole ready list is traversed each time, per the handout.
Timeline runAging(const vector<Process> &procs, int lastInstant, int q);
    
Timeline runPolicy(const Policy &p, const Input &in)
    {
        switch (p.policyId)
        {
            case 1: return runFCFS(in.procs, in.lastInstant);
            case 2: return runRR(in.procs, in.lastInstant, p.params);
            case 3: return runSPN(in.procs, in.lastInstant);
            case 4: return runSRT(in.procs, in.lastInstant);
            case 5: return runHRRN(in.procs, in.lastInstant);
            case 6: return runFeedback(in.procs, in.lastInstant, false);
            case 7: return runFeedback(in.procs, in.lastInstant, true);
            case 8: return runAging(in.procs, in.lastInstant, p.params);
        }
        return Timeline(in.lastInstant, IDLE);   // unknown policy number: empty timeline
    }
// ============================================================================
// [PERSON A] main
// ============================================================================

int main()
{
    Input input = parseInput();

    for (const Policy &p : input.policies)
    {
        Input run = input;                          // a copy we can change
        if (!input.tracingMode && p.policyId != 8)  // stats mode: simulate until everyone finishes
        {
            int maxArrival = 0, totalService = 0;
            for (const Process &pr : input.procs)
            {
                maxArrival = max(maxArrival, pr.arrivalTime);
                totalService += pr.servicePolicyNumber;
            }
            run.lastInstant = max(input.lastInstant, maxArrival + totalService);
        }

        Timeline tl = runPolicy(p, run);

        if (input.tracingMode)
            printTrace(p, input.procs, tl, input.lastInstant);
        else
            printStats(p, input.procs, tl, run.lastInstant);
    }
    return 0;
}

// ============================================================================
// Stubs: fill in below. Each person keeps their own block together so
// merging is just copy-paste.
// ============================================================================

// ---------------------------- [PERSON A] ------------------------------------
Timeline runFeedback(const vector<Process> &procs, int lastInstant,
                     bool exponential)
{
     return Timeline(lastInstant, IDLE);
}

Timeline runAging(const vector<Process> &procs, int lastInstant, int q)
{
     return Timeline(lastInstant, IDLE);
}

