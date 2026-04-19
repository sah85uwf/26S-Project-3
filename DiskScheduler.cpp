/*
Name: Sophia Herrmann
Course: COP4610
Project: 3
*/

#include "DiskScheduler.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <cmath>

using namespace std;

DiskScheduler::DiskScheduler() {
    fullStrokeSeek = 0.0;
    numTracks = 0;
    sectorsPerTrack = 0;
    rpm = 0;
    transferTime = 0.0;
    seekPerTrack = 0.0;
    rotationTime = 0.0;
    searchPerSector = 0.0;
}

void DiskScheduler::readInput(const string& filename) {
    ifstream file(filename);

    if (!file) {
        cout << "Error: could not open input file." << endl;
        return;
    }

    file >> fullStrokeSeek;
    file >> numTracks;
    file >> sectorsPerTrack;
    file >> rpm;
    file >> transferTime;

    seekPerTrack = fullStrokeSeek / numTracks;
    rotationTime = (60.0 / rpm) * 1000.0;
    searchPerSector = rotationTime / sectorsPerTrack;

    int t, s;
    while (file >> t >> s) {
        Request r;
        r.track = t;
        r.sector = s;
        requests.push_back(r);
    }

    file.close();
}

void DiskScheduler::printInput() const {
    cout << "Disk Parameters" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Full stroke seek time:     " << fullStrokeSeek << " ms" << endl;
    cout << "Number of tracks:          " << numTracks << endl;
    cout << "Sectors per track:         " << sectorsPerTrack << endl;
    cout << "Disk speed:                " << rpm << " rpm" << endl;
    cout << "Transfer time per sector:  " << transferTime << " ms" << endl;
    cout << endl;

    cout << "Calculated Values" << endl;
    cout << "----------------------------------------" << endl;
    cout << fixed << setprecision(3);
    cout << "Seek time per track:       " << seekPerTrack << " ms" << endl;
    cout << "Rotational latency:        " << rotationTime << " ms" << endl;
    cout << "Search time per sector:    " << searchPerSector << " ms" << endl;
    cout << endl;

    cout << "Request List" << endl;
    cout << "----------------------------------------" << endl;
    for (size_t i = 0; i < requests.size(); i++) {
        cout << i + 1 << ". Track " << requests[i].track
             << ", Sector " << requests[i].sector << endl;
    }
    cout << endl;
}

double DiskScheduler::calculateSeek(int currentTrack, int nextTrack) {
    return fabs(nextTrack - currentTrack) * seekPerTrack;
}

double DiskScheduler::calculateSearch(int currentSector, int nextSector) {
    int diff = nextSector - currentSector;

    if (diff < 0) {
        diff += sectorsPerTrack;
    }

    return diff * searchPerSector;
}

vector<RowResult> DiskScheduler::buildResults(const vector<Request>& order) {
    vector<RowResult> rows;
    int currentTrack = 0;
    int currentSector = 0;

    for (size_t i = 0; i < order.size(); i++) {
        RowResult row;
        row.track = order[i].track;
        row.sector = order[i].sector;
        row.seekTime = calculateSeek(currentTrack, order[i].track);

        if (order[i].track == currentTrack) {
            row.searchTime = calculateSearch(currentSector, order[i].sector);
        } else {
            row.searchTime = calculateSearch(0, order[i].sector);
        }

        row.transferTime = transferTime;

        rows.push_back(row);

        currentTrack = order[i].track;
        currentSector = order[i].sector;
    }

    return rows;
}

void DiskScheduler::printTable(const string& title, const vector<RowResult>& rows) {
    double totalSeek = 0.0;
    double totalSearch = 0.0;
    double totalTransfer = 0.0;

    cout << title << endl;
    cout << "-------------------------------------------------------------" << endl;
    cout << left
         << setw(10) << "Track"
         << setw(10) << "Sector"
         << setw(14) << "Seek Time"
         << setw(14) << "Search Time"
         << setw(18) << "Data Transfer" << endl;
    cout << "-------------------------------------------------------------" << endl;

    cout << fixed << setprecision(3);

    for (size_t i = 0; i < rows.size(); i++) {
        cout << left
             << setw(10) << rows[i].track
             << setw(10) << rows[i].sector
             << setw(14) << rows[i].seekTime
             << setw(14) << rows[i].searchTime
             << setw(18) << rows[i].transferTime << endl;

        totalSeek += rows[i].seekTime;
        totalSearch += rows[i].searchTime;
        totalTransfer += rows[i].transferTime;
    }

    cout << "-------------------------------------------------------------" << endl;
    cout << left
         << setw(20) << "TOTAL"
         << setw(14) << totalSeek
         << setw(14) << totalSearch
         << setw(18) << totalTransfer << endl;

    cout << endl;
    cout << "Total Time = "
         << (totalSeek + totalSearch + totalTransfer) << " ms" << endl;
    cout << endl;
}

void DiskScheduler::runUnoptimized() {
    vector<RowResult> rows = buildResults(requests);
    printTable("Unoptimized", rows);
}

void DiskScheduler::runOptimized() {
    vector<Request> sorted = requests;

    sort(sorted.begin(), sorted.end(), [](const Request& a, const Request& b) {
        if (a.track == b.track) {
            return a.sector < b.sector;
        }
        return a.track < b.track;
    });

    vector<RowResult> rows = buildResults(sorted);
    printTable("Optimized", rows);
}