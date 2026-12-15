#include <iostream>
#include <iomanip>
using namespace std;
typedef long long ll;

//Student details
const char STUDENT_NAME[] = "Muhammad Talha Kamran";
const char STUDENT_CMS[] = "602483";


const ll MODW = 1000003;
const int MR = 20;
// Index of each personal value inside the array person[]
const int I_ID = 0, I_N = 1, I_PCT = 2, I_VAR = 3, I_M = 4, I_Q = 5, I_R = 6;
const int I_C = 7, I_SM = 8, I_DIR = 9, I_KW = 10, I_KB = 11, I_NR = 12, I_K = 13;
const char pdNames[14][5] = {"ID  ", "N   ", "PCT ", "VAR ", "M   ", "Q   ", "R   ",
                             "C   ", "SM  ", "DIR ", "KW  ", "KB  ", "NR  ", "K   "};
// Column of each mohalla value inside the table mohTable
const int M_TYPE = 0, M_SIZE = 1, M_L1 = 2, M_L2 = 3, M_NUM = 4, M_LR = 5, M_LC = 6, M_DEM = 7;
const char typeLetter[5] = {'?', 'H', 'S', 'R', 'F'};
const ll sizeLow[5] = {0, 50, 200, 300, 5};
const ll sizeHigh[5] = {0, 400, 1500, 6000, 60};
const ll perUnit[5] = {0, 120, 20, 75, 3000};
const char dirOrder[8][5] = {"NESW", "ESWN", "SWNE", "WNES", "NWSE", "WSEN", "SENW", "ENWS"};
const int NCMD = 15;
const char cmdNames[15][12] = {"ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES",
    "REPORT", "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"};

// Part 0: random numbers, signature, personal data 
// Moves the random generator one step forward.
// Input: rndState (by reference). Output: the new rndState (also returned).
ll nextRandom(ll &rndState) {
    rndState = (rndState * 48271) % 2147483647;
    return rndState;}
// Gives a random whole number from low to high.
// Input: rndState, lower, upper. Output: the random number.
ll rnd(ll &rndState, ll lower, ll upper) {
    return lower + nextRandom(rndState) % (upper - lower + 1);
}

// Sets the starting state for part p of this student's ID, then warms up 10 steps.
// Input: userId, part number pIdx. Output: rndState (by reference).
void startPart(ll &rndState, ll userId, ll pIdx) {
    rndState = userId * 10 + pIdx;
    for (int ix = 0; ix < 10; ix++) nextRandom(rndState);
}

//signature (checksum) from zero. Output: S (by reference).
void sigStart(ll &chk) {
    chk = 0;
}

// Mixes one number x into the signature: S = (S*31 + x) mod 1000000007.
// Input: valX. Output: chk (by reference).
void sigAdd(ll &chk, ll valX) {
    chk = (chk * 31 + valX) % 1000000007LL;
}

// Makes all personal values from the last 6 digits of the CMS ID.
void makePersonalData(ll cmsInput, ll person[]) {
    ll userId = cmsInput % 1000000;
    person[I_ID] = userId;
    person[I_N] = 12 + userId % 7;
    person[I_PCT] = 40 + userId % 31;
    person[I_VAR] = userId % 2;
    person[I_M] = 10 + userId % 6;
    person[I_Q] = 12000 + 500 * (userId % 13);
    person[I_R] = 12 + userId % 5;
    person[I_C] = 16 + (userId / 10) % 7;
    person[I_SM] = 5 + (userId / 100) % 3;
    person[I_DIR] = userId % 8;
    person[I_KW] = 2 + (userId / 1000) % 3;
    person[I_KB] = 3 + (userId / 10000) % 4;
    person[I_NR] = 6 + (userId / 7) % 3;
    person[I_K] = 20 + userId % 11;
}

// Part 0 output: prints every personal value and makes the P0 signature.
// Input: person[], doPrint (print or not). Output: sigList[0] is set.
void showPersonalData(ll person[], ll sigList[], bool doPrint) {
    ll chk;
    sigStart(chk);
    for (int ix = 0; ix < 14; ix++)
        if (doPrint) cout << pdNames[ix] << "= " << person[ix] << "\n";
    for (int ix = 1; ix < 14; ix++) sigAdd(chk, person[ix]);
    if (doPrint) cout << "P0 SIGNATURE = " << chk << "\n";
    sigList[0] = chk;
}

//Part 1: mohallas

// Chooses the type of a mohalla from a number 1..100.
// Input: tx. Output: type number 1 (Hospital), 2 (School), 4 (Factory) or 3 (Residential).
int pickType(ll tx) {
    if (tx <= 8) return 1;
    if (tx <= 20) return 2;
    if (tx <= 40) return 4;
    return 3;
}

// Makes one random code (two letters + 3 digits) that is different from the codes before it.
// Input: row ix, table mohTable, random state. Output: L1, L2, NUM of row ix are filled.
void makeCode(int ix, ll mohTable[][8], ll &rndState) {
    bool sameFlag;
    do {
        mohTable[ix][M_L1] = 'A' + rnd(rndState, 0, 25);
        mohTable[ix][M_L2] = 'A' + rnd(rndState, 0, 25);
        mohTable[ix][M_NUM] = rnd(rndState, 100, 999);
        sameFlag = false;
        for (int jx = 0; jx < ix; jx++)
            if (mohTable[jx][M_L1] == mohTable[ix][M_L1] && mohTable[jx][M_L2] == mohTable[ix][M_L2] &&
                mohTable[jx][M_NUM] == mohTable[ix][M_NUM]) sameFlag = true;
    } while (sameFlag);
}

// Makes all N mohallas with random data and demand = size * perUnit[type].
// Input: userId, person[]. Output: table mohTable filled; returns total demand D.
ll createMohallas(ll userId, ll person[], ll mohTable[][8]) {
    ll rndState, totDemand = 0;
    startPart(rndState, userId, 1);
    for (int ix = 0; ix < person[I_N]; ix++) {
        int typeArr = pickType(rnd(rndState, 1, 100));
        mohTable[ix][M_TYPE] = typeArr;
        mohTable[ix][M_SIZE] = rnd(rndState, sizeLow[typeArr], sizeHigh[typeArr]);
        makeCode(ix, mohTable, rndState);
        mohTable[ix][M_LR] = rnd(rndState, 0, 99);
        mohTable[ix][M_LC] = rnd(rndState, 0, 99);
        mohTable[ix][M_DEM] = mohTable[ix][M_SIZE] * perUnit[typeArr];
        totDemand += mohTable[ix][M_DEM];
    }
    return totDemand;
}

// Prints the mohalla list, count and demand per type, and total demand.
// Input: numMoh, table mohTable, total demand totDemand. Output: printing only.
void showPeopleTable(int numMoh, ll mohTable[][8], ll totDemand) {
    int counter[5] = {0};
    ll totDem[5] = {0};
    for (int ix = 0; ix < numMoh; ix++) {
        cout << ix + 1 << " " << (char)mohTable[ix][M_L1] << (char)mohTable[ix][M_L2] << '-' << mohTable[ix][M_NUM]
             << " " << typeLetter[mohTable[ix][M_TYPE]] << " " << mohTable[ix][M_SIZE]
             << " " << mohTable[ix][M_DEM] << "  (" << mohTable[ix][M_LR] << ", " << mohTable[ix][M_LC] << ")\n";
        counter[mohTable[ix][M_TYPE]]++;
        totDem[mohTable[ix][M_TYPE]] += mohTable[ix][M_DEM];
    }
    cout << "\nType Count total Demand\n";
    for (int kx = 1; kx <= 4; kx++)
        cout << typeLetter[kx] << "   " << counter[kx] << " " << totDem[kx] << "\n";
    cout << "\nTotal Demand D = " << totDemand << "\n";
}

// Part 1 output: prints the table (if show) and makes the P1 signature.
// Input: numMoh, mohTable, totDemand, doPrint. Output: sigList[1] is set.
void printPeople(int numMoh, ll mohTable[][8], ll totDemand, ll sigList[], bool doPrint) {
    if (doPrint) showPeopleTable(numMoh, mohTable, totDemand);
    ll chk;
    sigStart(chk);
    for (int ix = 0; ix < numMoh; ix++) {
        sigAdd(chk, mohTable[ix][M_TYPE]);
        sigAdd(chk, mohTable[ix][M_SIZE]);
        sigAdd(chk, mohTable[ix][M_L1]);
        sigAdd(chk, mohTable[ix][M_L2]);
        sigAdd(chk, '-');
        sigAdd(chk, '0' + mohTable[ix][M_NUM] / 100);
        sigAdd(chk, '0' + (mohTable[ix][M_NUM] / 10) % 10);
        sigAdd(chk, '0' + mohTable[ix][M_NUM] % 10);
        sigAdd(chk, mohTable[ix][M_LR]);
        sigAdd(chk, mohTable[ix][M_LC]);
        sigAdd(chk, mohTable[ix][M_DEM]);
    }
    sigAdd(chk, totDemand);
    if (doPrint) cout << "P1 SIGNATURE = " << chk << "\n";
    sigList[1] = chk;
}

// ---------- Part 2: sharing water fairly ----------

// Tells if mohalla a must be served before mohalla b in Policy A.
// Input: alloc, idxB, types typeArr[], demands demandArr[], varFlag. Output: true or false.
bool serversBefore(int alloc, int idxB, int typeArr[], ll demandArr[], int varFlag) {
    if (typeArr[alloc] != typeArr[idxB]) return typeArr[alloc] < typeArr[idxB];
    if (demandArr[alloc] != demandArr[idxB]) {
        if (varFlag == 0) return demandArr[alloc] < demandArr[idxB];
        return demandArr[alloc] > demandArr[idxB];
    }
    return alloc < idxB;
}

// Makes the serving order with selection sort (original arrays are not changed).
// Input: numMoh, typeArr[], demandArr[], varFlag. Output: serveOrder[] (mohalla numbers from 0).
void sortingOrder(int numMoh, int typeArr[], ll demandArr[], int varFlag, int serveOrder[]) {
    for (int ix = 0; ix < numMoh; ix++) serveOrder[ix] = ix;
    for (int ix = 0; ix < numMoh - 1; ix++) {
        int bestSel = ix;
        for (int jx = ix + 1; jx < numMoh; jx++)
            if (serversBefore(serveOrder[jx], serveOrder[bestSel], typeArr, demandArr, varFlag)) bestSel = jx;
        int tx = serveOrder[ix];
        serveOrder[ix] = serveOrder[bestSel];
        serveOrder[bestSel] = tx;
    }
}

// Policy A (priority): serve in order, full demand while water lasts.
void policyA(int numMoh, int typeArr[], ll demandArr[], int varFlag, ll waterAvail, ll alloc[], int serveOrder[]) {
    sortingOrder(numMoh, typeArr, demandArr, varFlag, serveOrder);
    ll remaining = waterAvail;
    for (int ix = 0; ix < numMoh; ix++) alloc[ix] = 0;
    for (int kx = 0; kx < numMoh; kx++) {
        int ix = serveOrder[kx];
        if (remaining >= demandArr[ix]) {
            alloc[ix] = demandArr[ix];
            remaining -= demandArr[ix];
        } else {
            alloc[ix] = remaining;
            remaining = 0;
        }
    }
}

// Policy B (same percentage): share V by demand, lost litres go to biggest remainders.

void policyB(int numMoh, ll demandArr[], ll waterAvail, ll totDemand, ll alloc[]) {
    ll remainder[100];
    ll acc = 0;
    for (int ix = 0; ix < numMoh; ix++) {
        alloc[ix] = waterAvail * demandArr[ix] / totDemand;
        remainder[ix] = waterAvail * demandArr[ix] % totDemand;
        acc += alloc[ix];}
    ll remaining = waterAvail - acc;
    bool usedFlag[100] = {false};
    for (ll tx = 0; tx < remaining; tx++) {
        int bestSel = -1;
        for (int ix = 0; ix < numMoh; ix++) {
            if (usedFlag[ix]) continue;
            if (bestSel == -1 || remainder[ix] > remainder[bestSel]) bestSel = ix;}
        usedFlag[bestSel] = true;
        alloc[bestSel]++;
    }
}

// Policy C (equal litres): from smallest demand up, each takes min(demand, equal share).
void policyC(int numMoh, ll demandArr[], ll waterAvail, ll alloc[]) {
    int orderIdx[100];
    for (int ix = 0; ix < numMoh; ix++) orderIdx[ix] = ix;
    for (int ix = 0; ix < numMoh - 1; ix++) {
        int bestSel = ix;
        for (int jx = ix + 1; jx < numMoh; jx++) {
            int valX = orderIdx[jx], valY = orderIdx[bestSel];
            if (demandArr[valX] < demandArr[valY] || (demandArr[valX] == demandArr[valY] && valX < valY)) bestSel = jx;}
        int tx = orderIdx[ix];
        orderIdx[ix] = orderIdx[bestSel];
        orderIdx[bestSel] = tx;}
    ll remaining = waterAvail;
    for (int kx = 0; kx < numMoh; kx++) {
        int ix = orderIdx[kx];
        ll eqShare = remaining / (numMoh - kx);
        alloc[ix] = (demandArr[ix] < eqShare) ? demandArr[ix] : eqShare;
        remaining -= alloc[ix];
    }
    for (int kx = 0; kx < numMoh && remaining > 0; kx++)
        if (alloc[kx] < demandArr[kx]) {
            alloc[kx]++;
            remaining--;
        }
}

// Measures one policy. Input: numMoh, demandArr[], alloc[]. Output: measArr[0]=how many received full,
void measure(int numMoh, ll demandArr[], ll alloc[], ll measArr[]) {
    measArr[0] = 0;
    measArr[1] = 0;
    measArr[2] = 100;
    ll pctSum = 0;
    for (int ix = 0; ix < numMoh; ix++) {
        if (alloc[ix] == demandArr[ix]) measArr[0]++;
        if (alloc[ix] == 0) measArr[1]++;
        ll pIdx = alloc[ix] * 100 / demandArr[ix];
        if (pIdx < measArr[2]) measArr[2] = pIdx;
        pctSum += pIdx;
    }
    measArr[3] = pctSum / numMoh;
}

// Prints the measures of one policy in one line. Input: policyName, measArr[]. Output: printing.
void showMeasures(const char policyName[], ll measArr[]) {
    cout << policyName << ": FULL " << measArr[0] << ", ZERO " << measArr[1]
         << ", MIN% " << measArr[2] << ", AVG% " << measArr[3] << "\n";
}

// Prints V, the order of Policy A, the table A/B/C and the measures.
// Input: numMoh, demandArr[], waterAvail, serveOrder[], litA[], litB[], litC[], measA[], measB[], measC[]. Output: printing.
void showShare(int numMoh, ll demandArr[], ll waterAvail, int serveOrder[], ll litA[], ll litB[], ll litC[],
               ll measA[], ll measB[], ll measC[]) {
    cout << "V = " << waterAvail << "\n";
    cout << "Policy A order:";
    for (int ix = 0; ix < numMoh; ix++) cout << " " << serveOrder[ix] + 1;
    cout << "\n\nNo  Demand  A  B  C\n";
    for (int ix = 0; ix < numMoh; ix++)
        cout << ix + 1 << " " << demandArr[ix] << " " << litA[ix] << " " << litB[ix] << " " << litC[ix] << "\n";
    cout << "\n";
    showMeasures("A", measA);
    showMeasures("B", measB);
    showMeasures("C", measC);
}

// Copies the demands and sorts them small to big (insertion sort).
void sortDemands(int numMoh, ll demandArr[], ll sortedDem[]) {
    for (int ix = 0; ix < numMoh; ix++) sortedDem[ix] = demandArr[ix];
    for (int ix = 1; ix < numMoh; ix++) {
        ll searchKey = sortedDem[ix];
        int jx = ix - 1;
        while (jx >= 0 && sortedDem[jx] > searchKey) {
            sortedDem[jx + 1] = sortedDem[jx];
            jx--;
        }
        sortedDem[jx + 1] = searchKey;
    }
}

// Binary search: how many sorted values are <= X.
int binSearch(ll sortedDem[], int numMoh, ll leftMat, int &cmpCount) {
    int lowPos = 0, highPos = numMoh;
    cmpCount = 0;
    while (lowPos < highPos) {
        int midPos = (lowPos + highPos) / 2;
        cmpCount++;
        if (sortedDem[midPos] <= leftMat) lowPos = midPos + 1;
        else highPos = midPos;
    }
    return lowPos;
}

// Linear search: how many sorted values are <= X (stops at the first bigger one).
int linSearch(ll sortedDem[], int numMoh, ll leftMat, int &cmpCount) {
    int scanPos = 0;
    cmpCount = 0;
    while (scanPos < numMoh) {
        cmpCount++;
        if (sortedDem[scanPos] > leftMat) break;
        scanPos++;
    }
    return scanPos;
}

// Answers the 3 questions "how many mohallas have demand <= X" both ways and adds to signature.
void answerQueries(int numMoh, ll sortedDem[], ll waterAvail, ll &chk, bool doPrint) {
    ll limitArr[3];
    limitArr[0] = waterAvail / numMoh;
    limitArr[1] = 50000;
    limitArr[2] = 250000;
    if (doPrint) cout << "\n";
    for (int qIdx = 0; qIdx < 3; qIdx++) {
        int binComps, linComps;
        int binResult = binSearch(sortedDem, numMoh, limitArr[qIdx], binComps);
        int linResult = linSearch(sortedDem, numMoh, limitArr[qIdx], linComps);
        if (doPrint)
            cout << "X" << qIdx + 1 << " = " << limitArr[qIdx] << ": binary answer " << binResult
                 << " (" << binComps << " comparisons)" << ", linear answer " << linResult
                 << " (" << linComps << " comparisons)\n";
        sigAdd(chk, limitArr[qIdx]);
        sigAdd(chk, binResult);
        sigAdd(chk, binComps);
        sigAdd(chk, linComps);
    }
}

// Part 2 output: runs policies A, B, C, prints results and makes the P2 signature.
void sharePeople(int numMoh, ll mohTable[][8], ll totDemand, ll person[], ll sigList[], bool doPrint) {
    int typeArr[100], serveOrder[100];
    ll demandArr[100], litA[100], litB[100], litC[100], sortedDem[100], measA[4], measB[4], measC[4];
    for (int ix = 0; ix < numMoh; ix++) {
        typeArr[ix] = (int)mohTable[ix][M_TYPE];
        demandArr[ix] = mohTable[ix][M_DEM];
    }
    ll waterAvail = totDemand * person[I_PCT] / 100;
    policyA(numMoh, typeArr, demandArr, (int)person[I_VAR], waterAvail, litA, serveOrder);
    policyB(numMoh, demandArr, waterAvail, totDemand, litB);
    policyC(numMoh, demandArr, waterAvail, litC);
    measure(numMoh, demandArr, litA, measA);
    measure(numMoh, demandArr, litB, measB);
    measure(numMoh, demandArr, litC, measC);
    if (doPrint) showShare(numMoh, demandArr, waterAvail, serveOrder, litA, litB, litC, measA, measB, measC);
    sortDemands(numMoh, demandArr, sortedDem);
    ll chk;
    sigStart(chk);
    sigAdd(chk, waterAvail);
    for (int ix = 0; ix < numMoh; ix++) sigAdd(chk, litA[ix]);
    for (int ix = 0; ix < numMoh; ix++) sigAdd(chk, litB[ix]);
    for (int kx = 0; kx < 4; kx++) sigAdd(chk, measA[kx]);
    for (int kx = 0; kx < 4; kx++) sigAdd(chk, measB[kx]);
    answerQueries(numMoh, sortedDem, waterAvail, chk, doPrint);
    if (doPrint) cout << "P2 SIGNATURE = " << chk << "\n";
    sigList[2] = chk;
}

//Part 3: emergency tanker (recursion)

// Version 1: tries "take" and "skip" for every request; litres limit is checked only at the end.
void rec1(int ix, ll litres, ll prioSum, int numReq, ll litreCap, ll litreArr[], ll prioArr[], bool taken[], bool bestSel[],
          ll bestVals[], ll &callCount) {
    callCount++;
    if (ix == numReq) {
        if (litres <= litreCap && (prioSum > bestVals[0] || (prioSum == bestVals[0] && litres < bestVals[1]))) {
            bestVals[0] = prioSum;
            bestVals[1] = litres;
            for (int kx = 0; kx < numReq; kx++) bestSel[kx] = taken[kx];
        }
        return;
    }
    taken[ix] = true;
    rec1(ix + 1, litres + litreArr[ix], prioSum + prioArr[ix], numReq, litreCap, litreArr, prioArr, taken, bestSel, bestVals, callCount);
    taken[ix] = false;
    rec1(ix + 1, litres, prioSum, numReq, litreCap, litreArr, prioArr, taken, bestSel, bestVals, callCount);
}

// Version 2: same, but a request is not taken if it already breaks the litres limit.
// Inputs and outputs are the same as rec1.
void rec2(int ix, ll litres, ll prioSum, int numReq, ll litreCap, ll litreArr[], ll prioArr[], bool taken[], bool bestSel[],
          ll bestVals[], ll &callCount) {
    callCount++;
    if (ix == numReq) {
        if (prioSum > bestVals[0] || (prioSum == bestVals[0] && litres < bestVals[1])) {
            bestVals[0] = prioSum;
            bestVals[1] = litres;
            for (int kx = 0; kx < numReq; kx++) bestSel[kx] = taken[kx];
        }
        return;
    }
    if (litres + litreArr[ix] <= litreCap) {
        taken[ix] = true;
        rec2(ix + 1, litres + litreArr[ix], prioSum + prioArr[ix], numReq, litreCap, litreArr, prioArr, taken, bestSel, bestVals, callCount);
        taken[ix] = false;
    }
    rec2(ix + 1, litres, prioSum, numReq, litreCap, litreArr, prioArr, taken, bestSel, bestVals, callCount);
}

// Version 3: same as version 2.
// smaller than the best found, this branch cannot win, so it is stopped.
// Inputs and outputs are like rec2, plus prioLeft[] (sum of priorities from ix to the end).
void rec3(int ix, ll litres, ll prioSum, int numReq, ll litreCap, ll litreArr[], ll prioArr[], ll prioLeft[], bool taken[],
          bool bestSel[], ll bestVals[], ll &callCount) {
    callCount++;
    if (prioSum + prioLeft[ix] < bestVals[0]) return;
    if (ix == numReq) {
        if (prioSum > bestVals[0] || (prioSum == bestVals[0] && litres < bestVals[1])) {
            bestVals[0] = prioSum;
            bestVals[1] = litres;
            for (int kx = 0; kx < numReq; kx++) bestSel[kx] = taken[kx];
        }
        return;
    }
    if (litres + litreArr[ix] <= litreCap) {
        taken[ix] = true;
        rec3(ix + 1, litres + litreArr[ix], prioSum + prioArr[ix], numReq, litreCap, litreArr, prioArr, prioLeft, taken, bestSel, bestVals, callCount);
        taken[ix] = false;
    }
    rec3(ix + 1, litres, prioSum, numReq, litreCap, litreArr, prioArr, prioLeft, taken, bestSel, bestVals, callCount);
}

// Makes M random requests (litres and priority) and the table of remaining priorities.
void makeRequests(ll userId, int numReq, ll litreArr[], ll prioArr[], ll prioLeft[]) {
    ll rndState;
    startPart(rndState, userId, 3);
    for (int jx = 0; jx < numReq; jx++) {
        litreArr[jx] = rnd(rndState, 10, 90) * 100;
        prioArr[jx] = rnd(rndState, 1, 9);
    }
    prioLeft[numReq] = 0;
    for (int jx = numReq - 1; jx >= 0; jx--) prioLeft[jx] = prioLeft[jx + 1] + prioArr[jx];
}

// Runs the three versions and compares them.
void runThree(int numReq, ll litreCap, ll litreArr[], ll prioArr[], ll prioLeft[], bool bestG1[], ll resultInfo[]) {
    bool taken[100], bestG2[100], bestG3[100];
    ll bestInfo1[2] = {0, 0}, bestInfo2[2] = {0, 0}, bestInfo3[2] = {0, 0};
    ll cntV1 = 0, cntV2 = 0, cntV3 = 0;
    for (int kx = 0; kx < numReq; kx++) {
        taken[kx] = false;
        bestG1[kx] = bestG2[kx] = bestG3[kx] = false;
    }
    rec1(0, 0, 0, numReq, litreCap, litreArr, prioArr, taken, bestG1, bestInfo1, cntV1);
    rec2(0, 0, 0, numReq, litreCap, litreArr, prioArr, taken, bestG2, bestInfo2, cntV2);
    rec3(0, 0, 0, numReq, litreCap, litreArr, prioArr, prioLeft, taken, bestG3, bestInfo3, cntV3);
    bool sameFlag = (bestInfo1[0] == bestInfo2[0] && bestInfo1[1] == bestInfo2[1] && bestInfo1[0] == bestInfo3[0] && bestInfo1[1] == bestInfo3[1]);
    for (int kx = 0; kx < numReq; kx++)
        if (bestG1[kx] != bestG2[kx] || bestG1[kx] != bestG3[kx]) sameFlag = false;
    resultInfo[0] = bestInfo1[0];
    resultInfo[1] = bestInfo1[1];
    resultInfo[2] = cntV1;
    resultInfo[3] = cntV2;
    resultInfo[4] = cntV3;
    resultInfo[9] = sameFlag ? 1 : 0;
}

// Small test with only the first 4 requests, limit Q4 = half of their litres.
void runSmall(ll litreArr[], ll prioArr[], bool smallGroup[], ll resultInfo[]) {
    bool taken[4];
    ll smallBest[2] = {0, 0}, callCount = 0;
    ll smallCap = (litreArr[0] + litreArr[1] + litreArr[2] + litreArr[3]) / 2;
    for (int kx = 0; kx < 4; kx++) {
        taken[kx] = false;
        smallGroup[kx] = false;
    }
    rec2(0, 0, 0, 4, smallCap, litreArr, prioArr, taken, smallGroup, smallBest, callCount);
    resultInfo[5] = smallCap;
    resultInfo[6] = smallBest[0];
    resultInfo[7] = smallBest[1];
    resultInfo[8] = callCount;
}

// Prints requests, best group, calls of the 3 versions, same-answer check and small test.
void showTanker(int numReq, ll litreArr[], ll prioArr[], bool bestG1[], bool smallGroup[], ll resultInfo[]) {
    cout << "Requests: \n";
    for (int jx = 0; jx < numReq; jx++)
        cout << jx + 1 << ": " << litreArr[jx] << " litres, priority " << prioArr[jx] << "\n";
    cout << "\nBest group is";
    for (int kx = 0; kx < numReq; kx++)
        if (bestG1[kx]) cout << " " << kx + 1;
    cout << "\nLitres = " << resultInfo[1] << ", Priority = " << resultInfo[0] << "\n";
    cout << "Calls: Version 1 = " << resultInfo[2] << ", Version 2 = " << resultInfo[3]
         << ", Version 3 = " << resultInfo[4] << "\n";
    cout << "SAME ANSWER IN ALL VERSIONS: " << (resultInfo[9] == 1 ? "YES" : "NO") << "\n";
    cout << "Small test: Q4 = " << resultInfo[5] << ", best group:";
    for (int kx = 0; kx < 4; kx++)
        if (smallGroup[kx]) cout << " " << kx + 1;
    cout << ", priority " << resultInfo[6] << ", litres " << resultInfo[7] << ", calls " << resultInfo[8] << "\n";
}

// Part 3 output: makes requests, runs versions, prints and makes the P3 signature.
// Input: userId, person[], doPrint. Output: sigList[3] is set.
void tanker(ll userId, ll person[], ll sigList[], bool doPrint) {
    int numReq = (int)person[I_M];
    ll litreArr[100], prioArr[100], prioLeft[101], resultInfo[10], chk;
    bool bestG1[100], smallGroup[4];
    makeRequests(userId, numReq, litreArr, prioArr, prioLeft);
    runThree(numReq, person[I_Q], litreArr, prioArr, prioLeft, bestG1, resultInfo);
    runSmall(litreArr, prioArr, smallGroup, resultInfo);
    if (doPrint) showTanker(numReq, litreArr, prioArr, bestG1, smallGroup, resultInfo);
    sigStart(chk);
    for (int jx = 0; jx < numReq; jx++) {
        sigAdd(chk, litreArr[jx]);
        sigAdd(chk, prioArr[jx]);
    }
    for (int kx = 0; kx < numReq; kx++)
        if (bestG1[kx]) sigAdd(chk, kx + 1);
    for (int kx = 0; kx <= 5; kx++) sigAdd(chk, resultInfo[kx]);
    for (int kx = 0; kx < 4; kx++)
        if (smallGroup[kx]) sigAdd(chk, kx + 1);
    for (int kx = 6; kx <= 8; kx++) sigAdd(chk, resultInfo[kx]);
    if (doPrint) cout << "P3 SIGNATURE = " << chk << "\n";
    sigList[3] = chk;
}

//Part 4: map the valley 
// In the map, cellType[r][c] is 0 = normal cell, 1 = well, 2 = rock.

// Absolute value of a whole number (own function). Input: valX. Output: |valX|.
int myAbs(int valX) {
    return valX < 0 ? -valX : valX;
}

// Finds the lowest neighbour of cell (r,c) that is lower than the cell itself.
// Neighbours are checked in the order of dirOrder[DIR]; rocks and edges are skipped.
bool nextCell(int rowNo, int colIdx, ll heightMap[][50], int cellType[][50], int numRows, int numCols, int flowDir,
              int &nextRow, int &nextCol) {
    if (cellType[rowNo][colIdx] == 1) return false;
    ll bestSel = heightMap[rowNo][colIdx];
    bool isFound = false;
    for (int kx = 0; kx < 4; kx++) {
        char dval = dirOrder[flowDir][kx];
        int rowNb = rowNo + (dval == 'S') - (dval == 'N');
        int colAlt = colIdx + (dval == 'E') - (dval == 'W');
        if (rowNb < 0 || rowNb >= numRows || colAlt < 0 || colAlt >= numCols || cellType[rowNb][colAlt] == 2) continue;
        if (heightMap[rowNb][colAlt] < bestSel) {
            bestSel = heightMap[rowNb][colAlt];
            nextRow = rowNb;
            nextCol = colAlt;
            isFound = true;
        }
    }
    return isFound;
}

// Recursive: follows the water downhill from (r,c) to the sink. Answers already found are
// remembered in sinkRowMem/sinkColMem, so every cell is solved only once.
void findSinkMem(int rowNo, int colIdx, ll heightMap[][50], int cellType[][50], int numRows, int numCols, int flowDir,
                 int sinkRowMem[][50], int sinkColMem[][50], ll &callCount, int &sinkRow, int &sinkCol) {
    callCount++;
    if (sinkRowMem[rowNo][colIdx] != -1) {
        sinkRow = sinkRowMem[rowNo][colIdx];
        sinkCol = sinkColMem[rowNo][colIdx];
        return;
    }
    int nextRow, nextCol;
    if (!nextCell(rowNo, colIdx, heightMap, cellType, numRows, numCols, flowDir, nextRow, nextCol)) {
        sinkRow = rowNo;
        sinkCol = colIdx;
    } else findSinkMem(nextRow, nextCol, heightMap, cellType, numRows, numCols, flowDir, sinkRowMem, sinkColMem, callCount, sinkRow, sinkCol);
    sinkRowMem[rowNo][colIdx] = sinkRow;
    sinkColMem[rowNo][colIdx] = sinkCol;
}

// Same recursion without memory (only to compare the number of calls).
void findSinkNo(int rowNo, int colIdx, ll heightMap[][50], int cellType[][50], int numRows, int numCols, int flowDir,
                ll &callCount, int &sinkRow, int &sinkCol) {
    callCount++;
    int nextRow, nextCol;
    if (!nextCell(rowNo, colIdx, heightMap, cellType, numRows, numCols, flowDir, nextRow, nextCol)) {
        sinkRow = rowNo;
        sinkCol = colIdx;
    } else findSinkNo(nextRow, nextCol, heightMap, cellType, numRows, numCols, flowDir, callCount, sinkRow, sinkCol);
}

// Collects all sinks and sorts them (lowest height first, then row, then column)..
int collectSinks(ll heightMap[][50], int cellType[][50], int numRows, int numCols, int sinkRowMem[][50], int sinkColMem[][50],
                 ll basinInfo[][2500]) {
    int sinkCount = 0;
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++)
            if (cellType[ix][jx] != 2 && sinkRowMem[ix][jx] == ix && sinkColMem[ix][jx] == jx) {
                basinInfo[0][sinkCount] = ix;
                basinInfo[1][sinkCount] = jx;
                sinkCount++;
            }
    for (int ix = 0; ix < sinkCount - 1; ix++) {
        int idxB = ix;
        for (int jx = ix + 1; jx < sinkCount; jx++) {
            ll valX = heightMap[basinInfo[0][jx]][basinInfo[1][jx]], valY = heightMap[basinInfo[0][idxB]][basinInfo[1][idxB]];
            if (valX < valY || (valX == valY && (basinInfo[0][jx] < basinInfo[0][idxB] ||
                (basinInfo[0][jx] == basinInfo[0][idxB] && basinInfo[1][jx] < basinInfo[1][idxB])))) idxB = jx;
        }
        for (int tx = 0; tx < 2; tx++) {
            ll tempVal = basinInfo[tx][ix];
            basinInfo[tx][ix] = basinInfo[tx][idxB];
            basinInfo[tx][idxB] = tempVal;
        }
    }
    return sinkCount;
}

// Gives every cell its basin letter and counts cells and rain water of each basin.
void nameBasins(ll rainAmt[][50], int cellType[][50], int numRows, int numCols, int sinkRowMem[][50], int sinkColMem[][50],
                char basinName[][50], ll basinInfo[][2500], int sinkCount) {
    for (int kx = 0; kx < sinkCount; kx++) {
        basinInfo[2][kx] = 0;
        basinInfo[3][kx] = 0;
    }
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) {
            basinName[ix][jx] = '#';
            if (cellType[ix][jx] == 2) continue;
            for (int kx = 0; kx < sinkCount; kx++)
                if (basinInfo[0][kx] == sinkRowMem[ix][jx] && basinInfo[1][kx] == sinkColMem[ix][jx]) {
                    basinName[ix][jx] = (kx < 26) ? 'A' + kx : 'a' + kx - 26;
                    basinInfo[2][kx]++;
                    basinInfo[3][kx] += rainAmt[ix][jx] * 200;
                }
        }
}

// Prints the flow map: ^ v < > = direction, o = natural sink, W = well, # = rock.
void printFlowMap(ll heightMap[][50], int cellType[][50], int numRows, int numCols, int flowDir) {
    cout << "\nFlow map:\n";
    for (int ix = 0; ix < numRows; ix++) {
        for (int jx = 0; jx < numCols; jx++) {
            int nextRow, nextCol;
            char letter;
            if (cellType[ix][jx] == 2) letter = '#';
            else if (cellType[ix][jx] == 1) letter = 'W';
            else if (!nextCell(ix, jx, heightMap, cellType, numRows, numCols, flowDir, nextRow, nextCol)) letter = 'o';
            else letter = nextRow < ix ? '^' : nextRow > ix ? 'v' : nextCol > jx ? '>' : '<';
            cout << letter << " ";
        }
        cout << "\n";
    }
}

// Prints the height map (if not a test), flow map, basin map, sink table and call counts.
void printMapReports(bool testMode, ll heightMap[][50], int cellType[][50], int numRows, int numCols, int flowDir,
                     char basinName[][50], ll basinInfo[][2500], int sinkCount, ll callsWithMem, ll callsNoMem) {
    if (!testMode) {
        cout << "Height map:\n";
        for (int ix = 0; ix < numRows; ix++) {
            for (int jx = 0; jx < numCols; jx++) cout << heightMap[ix][jx] << " ";
            cout << "\n";
        }
    }
    printFlowMap(heightMap, cellType, numRows, numCols, flowDir);
    cout << "\nBasin map:\n";
    for (int ix = 0; ix < numRows; ix++) {
        for (int jx = 0; jx < numCols; jx++) cout << basinName[ix][jx] << " ";
        cout << "\n";
    }
    cout << "\nName SinkRow SinkCol Height Type Cells Water\n";
    for (int kx = 0; kx < sinkCount; kx++) {
        int rowNo = (int)basinInfo[0][kx], colIdx = (int)basinInfo[1][kx];
        cout << basinName[rowNo][colIdx] << " " << rowNo << " " << colIdx << " " << heightMap[rowNo][colIdx] << " "
             << (cellType[rowNo][colIdx] == 1 ? "WELL" : "NATURAL") << " " << basinInfo[2][kx] << " " << basinInfo[3][kx] << "\n";
    }
    cout << "\nCalls with memory = " << callsWithMem << ", calls without memory = " << callsNoMem << "\n";
}

// Analyses a map: sinks, basins, call counts, printing, and (for the real map) the P4 signature.
void analyzeMap(bool testMode, ll heightMap[][50], ll rainAmt[][50], int cellType[][50], int numRows, int numCols, int flowDir,
                char basinName[][50], ll basinInfo[][2500], int &sinkCount, ll sigList[], bool doPrint) {
    int sinkRowMem[50][50], sinkColMem[50][50];
    ll callsWithMem = 0, callsNoMem = 0;
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) sinkRowMem[ix][jx] = sinkColMem[ix][jx] = -1;
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) {
            if (cellType[ix][jx] == 2) continue;
            int alloc, idxB;
            findSinkMem(ix, jx, heightMap, cellType, numRows, numCols, flowDir, sinkRowMem, sinkColMem, callsWithMem, alloc, idxB);
            findSinkNo(ix, jx, heightMap, cellType, numRows, numCols, flowDir, callsNoMem, alloc, idxB);
        }
    sinkCount = collectSinks(heightMap, cellType, numRows, numCols, sinkRowMem, sinkColMem, basinInfo);
    nameBasins(rainAmt, cellType, numRows, numCols, sinkRowMem, sinkColMem, basinName, basinInfo, sinkCount);
    if (doPrint) printMapReports(testMode, heightMap, cellType, numRows, numCols, flowDir, basinName, basinInfo, sinkCount, callsWithMem, callsNoMem);
    if (testMode) return;
    ll chk;
    sigStart(chk);
    for (int ix = 0; ix < numRows; ix++) for (int jx = 0; jx < numCols; jx++) sigAdd(chk, heightMap[ix][jx]);
    for (int ix = 0; ix < numRows; ix++) for (int jx = 0; jx < numCols; jx++) sigAdd(chk, basinName[ix][jx]);
    for (int kx = 0; kx < sinkCount; kx++)
        for (int tx = 0; tx < 4; tx++) sigAdd(chk, basinInfo[tx][kx]);
    sigAdd(chk, callsWithMem);
    sigAdd(chk, callsNoMem);
    if (doPrint) cout << "P4 SIGNATURE = " << chk << "\n";
    sigList[4] = chk;
}

// Marks "count" random free cells with the value val (1 = well, 2 = rock).
void markRandom(ll &rndState, int cellType[][50], int markVal, int markCount, int numRows, int numCols) {
    for (int kx = 0; kx < markCount; kx++) {
        int rowNo, colIdx;
        do {
            rowNo = (int)rnd(rndState, 0, numRows - 1);
            colIdx = (int)rnd(rndState, 0, numCols - 1);
        } while (cellType[rowNo][colIdx] != 0);
        cellType[rowNo][colIdx] = markVal;
    }
}

// Smooths the heights SM times: every cell becomes the average of itself and its 4 neighbours.
void smoothMap(ll heightMap[][50], int numRows, int numCols, int smoothRounds) {
    ll tempVal[50][50];
    for (int roundNo = 0; roundNo < smoothRounds; roundNo++) {
        for (int ix = 0; ix < numRows; ix++)
            for (int jx = 0; jx < numCols; jx++) {
                ll acc = heightMap[ix][jx];
                int size = 1;
                if (ix > 0)     { acc += heightMap[ix - 1][jx]; size++; }
                if (jx < numCols - 1) { acc += heightMap[ix][jx + 1]; size++; }
                if (ix < numRows - 1) { acc += heightMap[ix + 1][jx]; size++; }
                if (jx > 0)     { acc += heightMap[ix][jx - 1]; size++; }
                tempVal[ix][jx] = acc / size;
            }
        for (int ix = 0; ix < numRows; ix++)
            for (int jx = 0; jx < numCols; jx++) heightMap[ix][jx] = tempVal[ix][jx];
    }
}

// Builds the random valley: heights, smoothing, slope, wells, rocks and rain, then analyses it.
void mapValley(ll person[], ll heightMap[][50], ll rainAmt[][50], int cellType[][50], char basinName[][50],
               ll basinInfo[][2500], int &sinkCount, ll sigList[], bool doPrint) {
    int numRows = (int)person[I_R], numCols = (int)person[I_C];
    ll rndState;
    startPart(rndState, person[I_ID], 4);
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) {
            heightMap[ix][jx] = rnd(rndState, 0, 499);
            cellType[ix][jx] = 0;
        }
    smoothMap(heightMap, numRows, numCols, (int)person[I_SM]);
    int centerRow = (int)rnd(rndState, 0, numRows - 1), colAlt = (int)rnd(rndState, 0, numCols - 1);
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) heightMap[ix][jx] += 12 * (myAbs(ix - centerRow) + myAbs(jx - colAlt));
    markRandom(rndState, cellType, 1, (int)person[I_KW], numRows, numCols);
    markRandom(rndState, cellType, 2, (int)person[I_KB], numRows, numCols);
    int sinkRow = (int)rnd(rndState, 0, numRows - 1), sinkCol = (int)rnd(rndState, 0, numCols - 1);
    ll peakRain = rnd(rndState, 60, 120);
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) {
            ll valX = peakRain - 6 * (myAbs(ix - sinkRow) + myAbs(jx - sinkCol));
            rainAmt[ix][jx] = (valX < 0 || cellType[ix][jx] == 2) ? 0 : valX;
        }
    analyzeMap(false, heightMap, rainAmt, cellType, numRows, numCols, (int)person[I_DIR], basinName, basinInfo, sinkCount, sigList, doPrint);
}

// TESTMAP: reads R*C heights typed by the user and analyses that map (no wells, no rocks).
// Input: numRows, numCols, flowDir. Output: printing; map arrays are overwritten.
void testMap(int numRows, int numCols, int flowDir, ll heightMap[][50], ll rainAmt[][50], int cellType[][50],
             char basinName[][50], ll basinInfo[][2500], int &sinkCount, ll sigList[]) {
    for (int ix = 0; ix < numRows; ix++)
        for (int jx = 0; jx < numCols; jx++) {
            cin >> heightMap[ix][jx];
            cellType[ix][jx] = 0;
            rainAmt[ix][jx] = 0;
        }
    analyzeMap(true, heightMap, rainAmt, cellType, numRows, numCols, flowDir, basinName, basinInfo, sinkCount, sigList, true);
}

//Part 5: connect the reservoirs 

// Multiplies two n x n matrices (every step modulo 1000003): Z = X * Y.
void matMul(ll leftMat[][MR], ll rightMat[][MR], ll outMat[][MR], int dim, ll &counter) {
    ll tempMat[MR][MR];
    for (int ix = 0; ix < dim; ix++)
        for (int jx = 0; jx < dim; jx++) {
            tempMat[ix][jx] = 0;
            for (int kx = 0; kx < dim; kx++)
                tempMat[ix][jx] = (tempMat[ix][jx] + leftMat[ix][kx] * rightMat[kx][jx]) % MODW;
        }
    for (int ix = 0; ix < dim; ix++)
        for (int jx = 0; jx < dim; jx++) outMat[ix][jx] = tempMat[ix][jx];
    counter++;
}

// Method 1: W = A^K by multiplying K-1 times.
void walksRepeated(ll arrA[][MR], int walkLen, int size, ll walkMat[][MR], ll &counter) {
    for (int ix = 0; ix < size; ix++)
        for (int jx = 0; jx < size; jx++) walkMat[ix][jx] = arrA[ix][jx];
    for (int tx = 1; tx < walkLen; tx++) matMul(walkMat, arrA, walkMat, size, counter);
}

// Method 2 (recursive): A^k = (A^(k/2))^2, and one more A if k is odd.
void powerRec(ll arrA[][MR], int kx, ll resMat[][MR], int size, ll &counter) {
    if (kx == 1) {
        for (int ix = 0; ix < size; ix++)
            for (int jx = 0; jx < size; jx++) resMat[ix][jx] = arrA[ix][jx];
        return;
    }
    ll halfPow[MR][MR];
    powerRec(arrA, kx / 2, halfPow, size, counter);
    matMul(halfPow, halfPow, resMat, size, counter);
    if (kx % 2 == 1) matMul(resMat, arrA, resMat, size, counter);
}

// Determinant of an s x s matrix by expansion along row 0 (recursive, signs +,-,+,...).
ll det(ll mtx[][MR], int dimS, ll &callCount) {
    callCount++;
    if (dimS == 1) return mtx[0][0];
    ll detSum = 0;
    for (int colNo = 0; colNo < dimS; colNo++) {
        ll subMat[MR][MR];
        for (int ix = 1; ix < dimS; ix++) {
            int colAlt = 0;
            for (int jx = 0; jx < dimS; jx++) {
                if (jx == colNo) continue;
                subMat[ix - 1][colAlt++] = mtx[ix][jx];
            }
        }
        ll dval = det(subMat, dimS - 1, callCount);
        if (colNo % 2 == 0) detSum += mtx[0][colNo] * dval;
        else detSum -= mtx[0][colNo] * dval;
    }
    return detSum;
}

// Recursive: visits reservoir u and every reservoir connected to it.
void visit(int fromRes, int groupAdj[][MR], bool visited[], int numRes) {
    visited[fromRes] = true;
    for (int toRes = 0; toRes < numRes; toRes++)
        if (groupAdj[fromRes][toRes] == 1 && !visited[toRes]) visit(toRes, groupAdj, visited, numRes);
}

// Checks one group of numRes-1 pipes: can we reach every reservoir from A?
void checkGroup(int pickedPipes[], int pipeFrom[], int pipeTo[], int numRes, ll &groupCount, ll &planCount) {
    int groupAdj[MR][MR];
    bool visited[MR];
    groupCount++;
    for (int ix = 0; ix < numRes; ix++) {
        visited[ix] = false;
        for (int jx = 0; jx < numRes; jx++) groupAdj[ix][jx] = 0;
    }
    for (int kx = 0; kx < numRes - 1; kx++) {
        groupAdj[pipeFrom[pickedPipes[kx]]][pipeTo[pickedPipes[kx]]] = 1;
        groupAdj[pipeTo[pickedPipes[kx]]][pipeFrom[pickedPipes[kx]]] = 1;
    }
    visit(0, groupAdj, visited, numRes);
    for (int ix = 0; ix < numRes; ix++)
        if (!visited[ix]) return;
    planCount++;
}

// Recursive: builds every group of numRes-1 pipes (pipe numbers increasing) and checks each one.
void chooseRec(int startIdx, int counter, int pipeCount, int numRes, int pipeFrom[], int pipeTo[], int pickedPipes[],
               ll &groupCount, ll &planCount) {
    if (counter == numRes - 1) {
        checkGroup(pickedPipes, pipeFrom, pipeTo, numRes, groupCount, planCount);
        return;
    }
    for (int pIdx = startIdx; pIdx < pipeCount; pIdx++) {
        pickedPipes[counter] = pIdx;
        chooseRec(pIdx + 1, counter + 1, pipeCount, numRes, pipeFrom, pipeTo, pickedPipes, groupCount, planCount);
    }
}

// Makes the pipe list in order AB, AC, ... from the matrix.
int buildPipeList(int pipeMat[][MR], int numRes, int pipeFrom[], int pipeTo[]) {
    int pipeCount = 0;
    for (int fromRes = 0; fromRes < numRes; fromRes++)
        for (int toRes = fromRes + 1; toRes < numRes; toRes++)
            if (pipeMat[fromRes][toRes] == 1) {
                pipeFrom[pipeCount] = fromRes;
                pipeTo[pipeCount] = toRes;
                pipeCount++;
            }
    return pipeCount;
}

// Counts pipe plans two ways: determinant of the Laplacian (last row and column removed)
// and trying all groups of numRes-1 pipes.
// Input: pipeMat, numRes, pipeFrom[], pipeTo[], pipeCount. Output (by reference): detResult, detCallCount, groupCount, planCount.
void countPlans(int pipeMat[][MR], int numRes, int pipeFrom[], int pipeTo[], int pipeCount,
                ll &detResult, ll &detCallCount, ll &groupCount, ll &planCount) {
    ll laplace[MR][MR];
    int pickedPipes[MR];
    for (int ix = 0; ix < numRes; ix++)
        for (int jx = 0; jx < numRes; jx++) {
            if (ix == jx) {
                laplace[ix][jx] = 0;
                for (int kx = 0; kx < numRes; kx++) laplace[ix][jx] += pipeMat[ix][kx];
            } else laplace[ix][jx] = (pipeMat[ix][jx] == 1) ? -1 : 0;
        }
    detCallCount = 0;
    detResult = det(laplace, numRes - 1, detCallCount);
    groupCount = 0;
    planCount = 0;
    chooseRec(0, 0, pipeCount, numRes, pipeFrom, pipeTo, pickedPipes, groupCount, planCount);
}

// Prints the plans found by both methods. Input: the four counters. Output: printing.
void printPlans(ll detResult, ll detCallCount, ll groupCount, ll planCount) {
    cout << "Plans by determinant = " << detResult << " (det calls " << detCallCount << ")\n";
    cout << "Plans by groups = " << planCount << " (groups checked " << groupCount << ")\n";
}

// Makes the random pipes: 40% chance for each pair, then joins every reservoir that has no pipe to an earlier one with the one before it.
void makePipes(ll userId, int numRes, int pipeMat[][MR]) {
    ll rndState;
    startPart(rndState, userId, 5);
    for (int ix = 0; ix < numRes; ix++)
        for (int jx = 0; jx < numRes; jx++) pipeMat[ix][jx] = 0;
    for (int fromRes = 0; fromRes < numRes; fromRes++)
        for (int toRes = fromRes + 1; toRes < numRes; toRes++)
            if (rnd(rndState, 1, 100) <= 40) pipeMat[fromRes][toRes] = pipeMat[toRes][fromRes] = 1;
    for (int toRes = 1; toRes < numRes; toRes++) {
        bool hasLink = false;
        for (int fromRes = 0; fromRes < toRes; fromRes++)
            if (pipeMat[fromRes][toRes] == 1) hasLink = true;
        if (!hasLink) pipeMat[toRes - 1][toRes] = pipeMat[toRes][toRes - 1] = 1;
    }
}

// Prints a square matrix.
void printMatrix(ll matrix[][MR], int size) {
    for (int ix = 0; ix < size; ix++) {
        for (int jx = 0; jx < size; jx++) cout << matrix[ix][jx] << " ";
        cout << "\n";
    }
}

// Prints everything of Part 5 except the signature.
void showPipes(int numRes, int pipeCount, int pipeFrom[], int pipeTo[], ll arrA[][MR], ll arrSq[][MR], ll walkMat[][MR],
               int walkLen, ll mulCount1, ll mulCount2, bool sameFlag, ll counter[]) {
    cout << pipeCount << " pipes:";
    for (int kx = 0; kx < pipeCount; kx++) cout << " " << char('A' + pipeFrom[kx]) << char('A' + pipeTo[kx]);
    cout << "\n\nMatrix A:\n";
    printMatrix(arrA, numRes);
    cout << "\nDiagonal of A^2:";
    for (int ix = 0; ix < numRes; ix++) cout << " " << arrSq[ix][ix];
    cout << "\n\nMatrix W = A^" << walkLen << " (mod 1000003):\n";
    printMatrix(walkMat, numRes);
    cout << "\nMultiplications: Method 1 = " << mulCount1 << ", Method 2 = " << mulCount2 << "\n";
    cout << "SAME MATRIX BY BOTH METHODS: " << (sameFlag ? "YES" : "NO") << "\n\n";
    printPlans(counter[0], counter[1], counter[2], counter[3]);
}

// Part 5 output: pipes, walks (both methods), pipe plans (both methods) and P5 signature.
void pipes(ll person[], ll sigList[], bool doPrint) {
    int numRes = (int)person[I_NR], walkLen = (int)person[I_K], pipeMat[MR][MR], pipeFrom[200], pipeTo[200];
    ll arrA[MR][MR], arrSq[MR][MR], walkM1[MR][MR], walkM2[MR][MR], counter[4], unusedCnt = 0, mulCount1 = 0, mulCount2 = 0, chk;
    makePipes(person[I_ID], numRes, pipeMat);
    int pipeCount = buildPipeList(pipeMat, numRes, pipeFrom, pipeTo);
    for (int ix = 0; ix < numRes; ix++)
        for (int jx = 0; jx < numRes; jx++) arrA[ix][jx] = pipeMat[ix][jx];
    matMul(arrA, arrA, arrSq, numRes, unusedCnt);
    walksRepeated(arrA, walkLen, numRes, walkM1, mulCount1);
    powerRec(arrA, walkLen, walkM2, numRes, mulCount2);
    bool sameFlag = true;
    for (int ix = 0; ix < numRes; ix++)
        for (int jx = 0; jx < numRes; jx++)
            if (walkM1[ix][jx] != walkM2[ix][jx]) sameFlag = false;
    countPlans(pipeMat, numRes, pipeFrom, pipeTo, pipeCount, counter[0], counter[1], counter[2], counter[3]);
    if (doPrint) showPipes(numRes, pipeCount, pipeFrom, pipeTo, arrA, arrSq, walkM1, walkLen, mulCount1, mulCount2, sameFlag, counter);
    sigStart(chk);
    sigAdd(chk, numRes);
    sigAdd(chk, pipeCount);
    for (int kx = 0; kx < pipeCount; kx++) {
        sigAdd(chk, pipeFrom[kx]);
        sigAdd(chk, pipeTo[kx]);
    }
    for (int ix = 0; ix < numRes; ix++)
        for (int jx = 0; jx < numRes; jx++) sigAdd(chk, walkM1[ix][jx]);
    sigAdd(chk, mulCount1);
    sigAdd(chk, mulCount2);
    sigAdd(chk, counter[0]);
    sigAdd(chk, counter[1]);
    sigAdd(chk, counter[2]);
    sigAdd(chk, counter[3]);
    if (doPrint) cout << "P5 SIGNATURE = " << chk << "\n";
    sigList[5] = chk;
}

// TESTPIPES: reads m pipes like "A B" for n reservoirs and prints the plans by both methods.
void testPipes(int size, int pipeTotal) {
    int pipeMat[MR][MR], pipeFrom[200], pipeTo[200];
    ll detResult, detCallCount, groupCount, planCount;
    for (int ix = 0; ix < size; ix++)
        for (int jx = 0; jx < size; jx++) pipeMat[ix][jx] = 0;
    for (int kx = 0; kx < pipeTotal; kx++) {
        char chA, chB;
        cin >> chA >> chB;
        if (chA >= 'a' && chA <= 'z') chA -= 32;
        if (chB >= 'a' && chB <= 'z') chB -= 32;
        int fromRes = chA - 'A', toRes = chB - 'A';
        if (fromRes < 0 || toRes < 0 || fromRes >= size || toRes >= size || fromRes == toRes) continue;
        pipeMat[fromRes][toRes] = pipeMat[toRes][fromRes] = 1;
    }
    int pipeCount = buildPipeList(pipeMat, size, pipeFrom, pipeTo);
    countPlans(pipeMat, size, pipeFrom, pipeTo, pipeCount, detResult, detCallCount, groupCount, planCount);
    printPlans(detResult, detCallCount, groupCount, planCount);
}

//Part 6: control room 

// Length of a text (counts characters until the end marker 0).
int tLen(const char txt[]) {
    int size = 0;
    while (txt[size] != 0) size++;
    return size;
}

// Compares two texts.
int tCmp(const char alloc[], const char idxB[]) {
    int ix = 0;
    while (alloc[ix] != 0 && alloc[ix] == idxB[ix]) ix++;
    return (int)(unsigned char)alloc[ix] - (int)(unsigned char)idxB[ix];
}

// Copies the text s into d.
void tCopy(char dval[], const char txt[]) {
    int ix = 0;
    while ((dval[ix] = txt[ix]) != 0) ix++;
}

// Changes small letters to capital letters.
void tUpper(char txt[]) {
    for (int ix = 0; txt[ix] != 0; ix++)
        if (txt[ix] >= 'a' && txt[ix] <= 'z') txt[ix] = txt[ix] - 32;
}

// Splits a line into words separated by spaces.
int tSplit(const char inputLine[], char words[][101], int maxWords) {
    int size = 0, ix = 0;
    while (inputLine[ix] != 0 && size < maxWords) {
        while (inputLine[ix] != 0 && inputLine[ix] <= ' ') ix++;
        if (inputLine[ix] == 0) break;
        int kx = 0;
        while (inputLine[ix] != 0 && inputLine[ix] > ' ') words[size][kx++] = inputLine[ix++];
        words[size][kx] = 0;
        size++;
    }
    return size;
}

// Changes a text to a number.
int tNum(const char txt[], ll &toRes) {
    int size = tLen(txt);
    if (size == 0 || size > 9) return 1;
    toRes = 0;
    for (int ix = 0; ix < size; ix++) {
        if (txt[ix] < '0' || txt[ix] > '9') return 1;
        toRes = toRes * 10 + (txt[ix] - '0');
    }
    return 0;
}

// Makes the code texts (like GA-681) and sorts them for the binary search of FIND.
void buildCodes(int numMoh, ll mohTable[][8], char codeText[][7], int codeRank[]) {
    for (int ix = 0; ix < numMoh; ix++) {
        codeText[ix][0] = (char)mohTable[ix][M_L1];
        codeText[ix][1] = (char)mohTable[ix][M_L2];
        codeText[ix][2] = '-';
        codeText[ix][3] = '0' + mohTable[ix][M_NUM] / 100;
        codeText[ix][4] = '0' + (mohTable[ix][M_NUM] / 10) % 10;
        codeText[ix][5] = '0' + mohTable[ix][M_NUM] % 10;
        codeText[ix][6] = 0;
        codeRank[ix] = ix;
    }
    for (int ix = 0; ix < numMoh - 1; ix++) {
        int idxB = ix;
        for (int jx = ix + 1; jx < numMoh; jx++)
            if (tCmp(codeText[codeRank[jx]], codeText[codeRank[idxB]]) < 0) idxB = jx;
        int tx = codeRank[ix];
        codeRank[ix] = codeRank[idxB];
        codeRank[idxB] = tx;
    }
}

// Binary search of a code in the sorted code list.
int findCode(const char searchKey[], char codeText[][7], int codeRank[], int numMoh, int &cmpCount) {
    int lowPos = 0, highPos = numMoh - 1;
    cmpCount = 0;
    while (lowPos <= highPos) {
        int midPos = (lowPos + highPos) / 2;
        cmpCount++;
        int colIdx = tCmp(searchKey, codeText[codeRank[midPos]]);
        if (colIdx == 0) return codeRank[midPos];
        if (colIdx < 0) highPos = midPos - 1;
        else lowPos = midPos + 1;
    }
    return -1;
}

// Adds one character at the end of the report.
void putCh(char smsText[], int &textLen, char colIdx) {
    smsText[textLen] = colIdx;
    textLen++;
}

// Adds a number to the report digit by digit.
void putNum(char smsText[], int &textLen, int size) {
    char tx[12];
    int kx = 0;
    while (size > 0) {
        tx[kx++] = '0' + size % 10;
        size /= 10;
    }
    while (kx > 0) putCh(smsText, textLen, tx[--kx]);
}

// Builds the report: KAREZ + 6-digit ID + ':' + basin map rows joined by '/' each row run-length encoded (count then letter, count only if more than 1).
void buildReport(ll userId, char basinName[][50], int numRows, int numCols, char smsText[], int &textLen) {
    textLen = 0;
    const char prefix[] = "KAREZ";
    for (int ix = 0; prefix[ix] != 0; ix++) putCh(smsText, textLen, prefix[ix]);
    for (ll pIdx = 100000; pIdx >= 1; pIdx /= 10) putCh(smsText, textLen, '0' + (userId / pIdx) % 10);
    putCh(smsText, textLen, ':');
    for (int ix = 0; ix < numRows; ix++) {
        int jx = 0;
        while (jx < numCols) {
            int kx = jx;
            while (kx < numCols && basinName[ix][kx] == basinName[ix][jx]) kx++;
            if (kx - jx > 1) putNum(smsText, textLen, kx - jx);
            putCh(smsText, textLen, basinName[ix][jx]);
            jx = kx;
        }
        if (ix < numRows - 1) putCh(smsText, textLen, '/');
    }
    smsText[textLen] = 0;
}

// Decodes the report back into a map and compares it with the basin map (round trip).
bool decodeCheck(const char smsText[], char basinName[][50], int numRows, int numCols) {
    char decoded[50][50];
    int ix = 0, rowCount = 0, colNo = 0;
    while (smsText[ix] != 0 && smsText[ix] != ':') ix++;
    if (smsText[ix] == 0) return false;
    ix++;
    while (true) {
        if (smsText[ix] == '/' || smsText[ix] == 0) {
            if (colNo != numCols || rowCount >= numRows) return false;
            rowCount++;
            colNo = 0;
            if (smsText[ix] == 0) break;
            ix++;
            continue;
        }
        int counter = 0;
        bool hasDigits = false;
        while (smsText[ix] >= '0' && smsText[ix] <= '9') {
            counter = counter * 10 + (smsText[ix] - '0');
            hasDigits = true;
            ix++;
        }
        if (!hasDigits) counter = 1;
        if (smsText[ix] == 0 || smsText[ix] == '/') return false;
        char letter = smsText[ix++];
        for (int tx = 0; tx < counter; tx++) {
            if (colNo >= numCols || rowCount >= numRows) return false;
            decoded[rowCount][colNo++] = letter;
        }
    }
    if (rowCount != numRows) return false;
    for (int alloc = 0; alloc < numRows; alloc++)
        for (int idxB = 0; idxB < numCols; idxB++)
            if (decoded[alloc][idxB] != basinName[alloc][idxB]) return false;
    return true;
}

// Hash of a text: h = (h*131 + ch) mod 1000000007. Input: smsText, textLen. Output: the hash.
ll hashText(const char smsText[], int textLen) {
    ll hashVal = 0;
    for (int ix = 0; ix < textLen; ix++) hashVal = (hashVal * 131 + smsText[ix]) % 1000000007LL;
    return hashVal;
}

// Basin supply. A mohalla sits in cell (LR*R/100, LC*C/100); a rock cell means CUT OFF (gets 0).For each basin: if its mohallas need no more than its water, all get full demand otherwise the basin water is shared by Policy B among its mohallas only.
void computeSupply(int numMoh, ll mohTable[][8], int cellType[][50], char basinName[][50], ll basinInfo[][2500], int sinkCount,
                   int numRows, int numCols, ll received[], int basinOf[], bool isCutOff[], ll &litresOut, ll &remaining,
                   int &cutCount) {
    ll waterLeft[2500];
    for (int kx = 0; kx < sinkCount; kx++) waterLeft[kx] = basinInfo[3][kx];
    for (int ix = 0; ix < numMoh; ix++) {
        int rowNo = (int)(mohTable[ix][M_LR] * numRows / 100), colIdx = (int)(mohTable[ix][M_LC] * numCols / 100);
        received[ix] = 0;
        isCutOff[ix] = (cellType[rowNo][colIdx] == 2);
        basinOf[ix] = -1;
        if (!isCutOff[ix]) {
            char letter = basinName[rowNo][colIdx];
            basinOf[ix] = (letter >= 'A' && letter <= 'Z') ? letter - 'A' : letter - 'a' + 26;
        }
    }
    for (int kx = 0; kx < sinkCount; kx++) {
        ll basinDem[100], alloc[100], totDem = 0;
        int memberIdx[100], counter = 0;
        for (int ix = 0; ix < numMoh; ix++)
            if (basinOf[ix] == kx) {
                memberIdx[counter] = ix;
                basinDem[counter] = mohTable[ix][M_DEM];
                totDem += mohTable[ix][M_DEM];
                counter++;
            }
        if (counter == 0) continue;
        if (totDem <= basinInfo[3][kx]) {
            for (int tx = 0; tx < counter; tx++) received[memberIdx[tx]] = basinDem[tx];
            waterLeft[kx] = basinInfo[3][kx] - totDem;
        } else {
            policyB(counter, basinDem, basinInfo[3][kx], totDem, alloc);
            for (int tx = 0; tx < counter; tx++) received[memberIdx[tx]] = alloc[tx];
            waterLeft[kx] = 0;
        }
    }
    litresOut = 0;
    remaining = 0;
    cutCount = 0;
    for (int ix = 0; ix < numMoh; ix++) {
        litresOut += received[ix];
        if (isCutOff[ix]) cutCount++;
    }
    for (int kx = 0; kx < sinkCount; kx++) remaining += waterLeft[kx];
}

// Gives the basin letter of mohalla i.
char basinLetter(int idxB, bool cutFlag) {
    if (cutFlag) return '#';
    return (idxB < 26) ? 'A' + idxB : 'a' + idxB - 26;
}

// Prints the supply table and the totals.
void showSupply(int numMoh, ll mohTable[][8], char codeText[][7], int basinOf[], bool isCutOff[], ll received[],
                ll litresOut, ll remaining, int cutCount) {
    cout << "\nNo Code Basin Demand Received Percent\n";
    for (int ix = 0; ix < numMoh; ix++) {
        cout << ix + 1 << " " << codeText[ix] << " " << basinLetter(basinOf[ix], isCutOff[ix]) << " "
             << mohTable[ix][M_DEM] << " " << received[ix] << " " << received[ix] * 100 / mohTable[ix][M_DEM] << "%";
        if (isCutOff[ix]) cout << " CUT OFF";
        cout << "\n";
    }
    cout << "\nLitres delivered = " << litresOut << "\n";
    cout << "Mohallas cut off = " << cutCount << "\n";
    cout << "Water left in basins = " << remaining << "\n";
}

// Part 6 output: SMS report, length, SMS count, hash, round trip, basin supply, P6 signature.
void report(ll person[], ll mohTable[][8], ll heightMap[][50], ll rainAmt[][50], int cellType[][50], char basinName[][50],
            ll basinInfo[][2500], int &sinkCount, char codeText[][7], ll sigList[], bool doPrint) {
    int numMoh = (int)person[I_N], numRows = (int)person[I_R], numCols = (int)person[I_C], textLen, basinOf[100], cutCount;
    ll received[100], litresOut, remaining, chk;
    bool isCutOff[100];
    char smsText[6000];
    mapValley(person, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, sigList, false);
    buildReport(person[I_ID], basinName, numRows, numCols, smsText, textLen);
    int smsCount = (textLen + 159) / 160;
    ll hashOut = hashText(smsText, textLen);
    if (doPrint) {
        cout << smsText << "\n" << "Length = " << textLen << "\n" << "SMS needed = " << smsCount << "\n";
        cout << "Hash = " << hashOut << "\n";
        cout << (decodeCheck(smsText, basinName, numRows, numCols) ? "ROUND TRIP: OK" : "ROUND TRIP: FAILED") << "\n";
    }
    computeSupply(numMoh, mohTable, cellType, basinName, basinInfo, sinkCount, numRows, numCols, received, basinOf, isCutOff, litresOut, remaining, cutCount);
    if (doPrint) showSupply(numMoh, mohTable, codeText, basinOf, isCutOff, received, litresOut, remaining, cutCount);
    sigStart(chk);
    sigAdd(chk, textLen);
    sigAdd(chk, smsCount);
    sigAdd(chk, hashOut);
    for (int ix = 0; ix < numMoh; ix++) {
        sigAdd(chk, basinLetter(basinOf[ix], isCutOff[ix]));
        sigAdd(chk, received[ix]);
    }
    sigAdd(chk, litresOut);
    sigAdd(chk, remaining);
    if (doPrint) cout << "P6 SIGNATURE = " << chk << "\n";
    sigList[6] = chk;
}

// FINAL signature: mixes P0 to P6 in order.
ll finalSig(ll signatureList[]) {
    ll chk;
    sigStart(chk);
    for (int ix = 0; ix < 7; ix++) sigAdd(chk, signatureList[ix]);
    return chk;
}

// Prints P0 to P6 and FINAL. 
void printSigs(ll signatureList[]) {
    for (int ix = 0; ix < 7; ix++) cout << "P" << ix << " SIGNATURE = " << signatureList[ix] << "\n";
    cout << "FINAL = " << finalSig(signatureList) << "\n";
}


// Runs Parts 0 to 6 in order.
void runAll(bool doPrint, ll person[], ll mohTable[][8], ll totDemand, ll heightMap[][50], ll rainAmt[][50], int cellType[][50],
            char basinName[][50], ll basinInfo[][2500], int &sinkCount, char codeText[][7], ll sigList[]) {
    showPersonalData(person, sigList, doPrint);
    printPeople((int)person[I_N], mohTable, totDemand, sigList, doPrint);
    sharePeople((int)person[I_N], mohTable, totDemand, person, sigList, doPrint);
    tanker(person[I_ID], person, sigList, doPrint);
    mapValley(person, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, sigList, doPrint);
    pipes(person, sigList, doPrint);
    report(person, mohTable, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, codeText, sigList, doPrint);
    if (doPrint) cout << "\n=== SIGNATURES ===\n";
}

// HELP command: lists all commands.
void help() {
    cout << "ID n         set your ID (0 to 999999) and print Part 0\n";
    cout << "PARAMS       print Part 0\n";
    cout << "PEOPLE       print Part 1\n";
    cout << "SHARE        print Part 2\n";
    cout << "TANKER       print Part 3\n";
    cout << "MAP          print Part 4\n";
    cout << "PIPES        print Part 5\n";
    cout << "REPORT       print Part 6\n";
    cout << "FIND code    find a mohalla by its code\n";
    cout << "TESTMAP r c  test Part 4 on your own map\n";
    cout << "TESTPIPES n m  test Part 5 on your own network\n";
    cout << "ALL          print Parts 0 to 6, then all signatures\n";
    cout << "SIGN         print only the signatures\n";
    cout << "HELP         list the commands\n";
    cout << "QUIT         stop the program\n";
}

// Finds the number (1 to 15) of a command word, or 0 if it is not a command.
int findCommand(const char firstWord[]) {
    int cmdNum = 0;
    for (int ix = 0; ix < NCMD; ix++)
        if (tCmp(firstWord, cmdNames[ix]) == 0) cmdNum = ix + 1;
    return cmdNum;
}

// Command ID: checks the number, makes all data of that ID and prints Part 0.
void cmdId(char words[][101], int wordCount, bool &idGiven, ll person[], ll mohTable[][8], ll &totDemand, char codeText[][7],
           int codeRank[], ll sigList[]) {
    ll idValue;
    if (wordCount < 2) {
        cout << "ERROR: missing value\n";
        return;
    }
    if (tNum(words[1], idValue) != 0) {
        cout << "ERROR: bad number\n";
        return;
    }
    if (idValue > 999999) {
        cout << "ERROR: ID must be from 0 to 999999\n";
        return;
    }
    makePersonalData(idValue, person);
    totDemand = createMohallas(person[I_ID], person, mohTable);
    buildCodes((int)person[I_N], mohTable, codeText, codeRank);
    idGiven = true;
    showPersonalData(person, sigList, true);
}

// Command FIND: searches a mohalla code (capital or small letters) and prints the result.
void cmdFind(char words[][101], int wordCount, int numMoh, char codeText[][7], int codeRank[]) {
    int cmpCount;
    if (wordCount < 2) {
        cout << "ERROR: missing value\n";
        return;
    }
    tUpper(words[1]);
    int foundIdx = findCode(words[1], codeText, codeRank, numMoh, cmpCount);
    if (foundIdx >= 0)
        cout << "Mohalla " << foundIdx + 1 << " (" << codeText[foundIdx] << ") found with "
             << cmpCount << " comparisons\n";
    else
        cout << "Code " << words[1] << " not found (" << cmpCount << " comparisons)\n";
}

// Commands TESTMAP and TESTPIPES: check the two numbers, then run the test.
void cmdTest(int testKind, char words[][101], int wordCount, int flowDir, ll heightMap[][50], ll rainAmt[][50],
             int cellType[][50], char basinName[][50], ll basinInfo[][2500], int &sinkCount, ll sigList[]) {
    ll num1, num2;
    if (wordCount < 3) {
        cout << "ERROR: missing value\n";
        return;
    }
    bool isBad = (tNum(words[1], num1) != 0 || tNum(words[2], num2) != 0);
    if (!isBad && testKind == 10 && (num1 < 1 || num1 > 50 || num2 < 1 || num2 > 50)) isBad = true;
    if (!isBad && testKind == 11 && (num1 < 2 || num1 > 20 || num2 > 190)) isBad = true;
    if (isBad) {
        cout << "ERROR: bad number\n";
        return;
    }
    if (testKind == 10) testMap((int)num1, (int)num2, flowDir, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, sigList);
    else testPipes((int)num1, (int)num2);
}

// Runs one command line (already split into words).
bool dispatch(char words[][101], int wordCount, bool &idGiven, ll person[], ll mohTable[][8], ll &totDemand,
              ll heightMap[][50], ll rainAmt[][50], int cellType[][50], char basinName[][50], ll basinInfo[][2500],
              int &sinkCount, char codeText[][7], int codeRank[], ll sigList[]) {
    tUpper(words[0]);
    int cmdNum = findCommand(words[0]);
    int numMoh = (int)person[I_N];
    if (cmdNum == 0) {
        cout << "ERROR: unknown command\n";
        return true;
    }
    if (cmdNum == 15) return false;
    if (cmdNum != 1 && cmdNum != 14 && !idGiven) {
        cout << "ERROR: give ID first\n";
        return true;
    }
    switch (cmdNum) {
    case 1: cmdId(words, wordCount, idGiven, person, mohTable, totDemand, codeText, codeRank, sigList); break;
    case 2: showPersonalData(person, sigList, true); break;
    case 3: printPeople(numMoh, mohTable, totDemand, sigList, true); break;
    case 4: sharePeople(numMoh, mohTable, totDemand, person, sigList, true); break;
    case 5: tanker(person[I_ID], person, sigList, true); break;
    case 6: mapValley(person, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, sigList, true); break;
    case 7: pipes(person, sigList, true); break;
    case 8: report(person, mohTable, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, codeText, sigList, true); break;
    case 9: cmdFind(words, wordCount, numMoh, codeText, codeRank); break;
    case 10: case 11:
        cmdTest(cmdNum, words, wordCount, (int)person[I_DIR], heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, sigList);
        break;
    case 12:
        runAll(true, person, mohTable, totDemand, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, codeText, sigList);
        printSigs(sigList);
        break;
    case 13:
        runAll(false, person, mohTable, totDemand, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, codeText, sigList);
        printSigs(sigList);
        break;
    case 14: help(); break;
    }
    return true;
}

// Reads command lines one by one until QUIT or the end of the input.
void runSession() {
    char inputLine[101], words[10][101], codeText[100][7], basinName[50][50];
    bool idGiven = false;
    ll person[14], mohTable[100][8], totDemand = 0, sigList[7] = {0}, heightMap[50][50], rainAmt[50][50], basinInfo[4][2500];
    int codeRank[100], cellType[50][50], sinkCount = 0;
    while (cin.getline(inputLine, 101)) {
        int wordCount = tSplit(inputLine, words, 10);
        if (wordCount == 0) continue;
        cout << ">> " << inputLine << "\n";
        if (!dispatch(words, wordCount, idGiven, person, mohTable, totDemand, heightMap, rainAmt, cellType, basinName, basinInfo, sinkCount, codeText,
                      codeRank, sigList)) break;
    }
}

// Program start: prints the first line (name and CMS ID), then runs the control room.
int main() {
    cout << "KAREZ-26 by " << STUDENT_NAME << ", " << STUDENT_CMS << "\n";
    runSession();
    return 0;
}
