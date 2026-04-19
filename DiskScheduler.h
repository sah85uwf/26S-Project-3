/*
Name: Sophia Herrmann
Course: COP4610
Project: 3
*/

#ifndef DISKSCHEDULER_H
#define DISKSCHEDULER_H

#include <vector>
#include <string>

using namespace std;

struct Request {
    int track;
    int sector;
};

struct RowResult {
    int track;
    int sector;
    double seekTime;
    double searchTime;
    double transferTime;
};

class DiskScheduler {
private:
    double fullStrokeSeek;
    int numTracks;
    int sectorsPerTrack;
    int rpm;
    double transferTime;

    vector<Request> requests;

    double seekPerTrack;
    double rotationTime;
    double searchPerSector;

    double calculateSeek(int currentTrack, int nextTrack);
    double calculateSearch(int currentSector, int nextSector);
    vector<RowResult> buildResults(const vector<Request>& order);
    void printTable(const string& title, const vector<RowResult>& rows);

public:
    DiskScheduler();

    void readInput(const string& filename);
    void printInput() const;

    void runUnoptimized();
    void runOptimized();
};

#endif