#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <vector>
#include <cstdio>
#include "Matching.h"
#include "Graph.h"
#include <cstdlib>
#include <sstream>
#include <cmath>
#include <chrono>
#include <algorithm>
#include <ctime>
#include <string.h>
#include "pathfinders.h"

using namespace std;
using namespace std::chrono;

const int MAX_CLUSTER = 100;
const int DOUBLE_INT = 10000;

struct cluster{
    vector<int> listPID;
    int tapId;
    int store; 
    int size;	
    int maxX;
    int maxY;
    int minX;
    int minY;
    int edgeSize;
};

struct allPin{
    vector<int> x;
    vector<int> y;
    vector<int> pid;
};

struct allTap{
    vector<int> x;
    vector<int> y;
    vector<int> tid;
};

struct groupOfNode{
    vector<int> x;
    vector<int> y;
    vector<int> cumulatedLength;
    int size;
};

struct groupOfEdge{
    vector<int> leftNode;
    vector<int> rightNode;
    vector<int> distance;
    int size;
};

struct oneSetEdge{
    vector<int> startEdgeX;
    vector<int> startEdgeY;
    vector<int> endEdgeX;
    vector<int> endEdgeY;
    int size;
    int eid;
    int next_eid;
};

typedef struct cluster Cluster;
typedef struct allPin AllPin;
typedef struct allTap AllTap;
typedef struct groupOfNode GroupOfNode;
typedef struct groupOfEdge GroupOfEdge;
typedef struct oneSetEdge OneSetEdge;

int manhattan_distance(const int x1, const int x2, const int y1, const int y2)
{
    int distance;
    int x_dif, y_dif;
    x_dif = x2 - x1;
    y_dif = y2 - y1;
    if(x_dif < 0)
        x_dif = -x_dif;
    if(y_dif < 0)
        y_dif = -y_dif;
    distance = x_dif + y_dif;
    return distance;
}

int edgeInSet(OneSetEdge &setOfEdges, int startX, int startY, int endX, int endY, vector<int> &setLength){
    setOfEdges.startEdgeX.push_back(startX);
    setOfEdges.startEdgeY.push_back(startY);
    setOfEdges.endEdgeX.push_back(endX);
    setOfEdges.endEdgeY.push_back(endY);
    setOfEdges.size++;
    setLength.push_back(manhattan_distance(startX, endX, startY, endY));
    return 0;
}

int main(int argc, char * argv[]){
    auto startTime = high_resolution_clock::now();
    if(argc != 5){
        cout << "Usage: ./cts --input <filename.in> --output <filename.out>\n";
        exit(0);
    }
    cout << "Processing..." << endl;
    //tap or pin info
    int totalPin = 0;
    int totalTap = 0;
    int inPin = 0; 
    int inTap = 0;
    //constrains
    int c_max_runtime = 0;
    int c_max_load = 0;
    int c_gridSize = 0;
    int c_capacity = 0;
    //input file state
    int inLine = 0;
    int inType = 0;   //0 = constrain, 1 = pin, 2 = pin -> tap, 3 = tap, 4 = tap -> relation, 5 = relation
    char prefix[100];

    int clusterIndex = 0;
    int tapIndex = 0;
    int notUsed = 0;
    int inPID = 0;
    int inTID = 0;
    int inRelation = 0;
    int tempX = 0;
    int tempY = 0;
    int totalWireLength = 0;

    Cluster cluster[MAX_CLUSTER];
    vector<int> pinListX;
    vector<int> pinListY;
    AllPin pinList;
    AllTap tapList;

    int cx1 = 0;
    int cx2 = 0;
    int cy1 = 0;
    int cy2 = 0;
    
    FILE * in_file = fopen(argv[2], "r");
    for(int i = 0;i < MAX_CLUSTER ;i++){
        //cluster[i].listPID = new vector<int>(0);
        cluster[i].tapId = 0;
        cluster[i].store = 0;
        cluster[i].size = 0;
        cluster[i].maxX = 0;
        cluster[i].maxY = 0;
        cluster[i].minX = 999999;
        cluster[i].minY = 999999;
        cluster[i].edgeSize = 0;
    }
    while(!feof(in_file)){
        if(inType == 0){
            switch (inLine) {
            case 0: //MAX_RUNTIME
                fscanf(in_file, "%s %d\n", prefix, & c_max_runtime);
                break;
            case 1: //MAX_LOAD
                fscanf(in_file, "%s %d\n", prefix, & c_max_load);
                break;
            case 2: //GRID_SIZE
                fscanf(in_file, "%s %d\n", prefix, & c_gridSize);
                break;
            case 3: //CAPACITY
                fscanf(in_file, "%s %d\n", prefix, & c_capacity);
                break;
            case 4: //Total cluster(tap number)
                fscanf(in_file, "%s %d\n", prefix, & totalTap);
                //cout << "in total tap = " << totalTap << endl;
                inTap = totalTap;
                inRelation = totalTap;
                break;
            case 5: //Pins number
                fscanf(in_file, "%s %d\n", prefix, & totalPin);
                inPin = totalPin;
                inType = 1;
                break;
            default: //useless
                break;
            }
        }else if(inType == 1){
            if(inPin != 0){
                fscanf(in_file, "CLUSTER %d PIN %d %d %d\n",& clusterIndex, & inPID, & tempX, & tempY);
                cluster[clusterIndex].listPID.push_back(inPID);
                cluster[clusterIndex].size++;
                cluster[clusterIndex].store++;
                tempX *= 10;
                tempY *= 10;
                if(tempX <= cluster[clusterIndex].minX){
                    cluster[clusterIndex].minX = tempX;
                }
                if(tempY <= cluster[clusterIndex].minY){
                    cluster[clusterIndex].minY = tempY;
                }
                if(tempX >= cluster[clusterIndex].maxX){
                    cluster[clusterIndex].maxX = tempX;
                }
                if(tempY >= cluster[clusterIndex].maxY){
                    cluster[clusterIndex].maxY = tempY;
                }
                pinListX.push_back(tempX);
                pinListY.push_back(tempY);
                inPin--;
            }else{
                inType = 2;
            }
        }else if(inType == 2 || inType == 4){
            fscanf(in_file, "%s %d\n", prefix, & notUsed);
            inType++;
        }else if(inType == 3){
            if(inTap != 0){
                fscanf(in_file, "TAP %d %d %d\n", & inTID, & tempX, & tempY);
                tempX *= 10;
                tempY *= 10;
                tapList.x.push_back(tempX);
                tapList.y.push_back(tempY);
                tapList.tid.push_back(inTID);
                inTap--;
            }else{
                inType = 4;
            }
        }else{ //inType == 5
            if(inRelation != 0){
                fscanf(in_file, "TAP %d CLUSTER %d\n", & tapIndex, & clusterIndex);
                cluster[clusterIndex].tapId = tapIndex;
                inRelation--;
            }else{
                break;
            }
        }
        inLine++;
    }

    //grid for Capacity, init
    int gridSize = c_gridSize * 10;
    int gridCapacity[gridSize][gridSize];
    for(int i = 0; i < gridSize; i++){
        for(int j = 0; j < gridSize; j++){
            gridCapacity[i][j] = 0;
        }
    }

    //pin reordering
    int count = 0;
    int pinNum = 0;
    int tempId = 0;
    int inSuccess = 0;
    for(int i = 0; i < totalTap; i++){
        for(int j = 0; j < cluster[i].size; j++){
            pinNum++;
        }
    }
    for(int i = 0; i < pinNum; i++){
        count = 0;
        inSuccess = 0;
        for(int j = 0; j < totalTap; j++){
            for(int k = 0; k < cluster[j].size; k++){
                if(cluster[j].listPID.at(k) == i){
                    pinList.x.push_back(pinListX.at(count));
                    pinList.y.push_back(pinListY.at(count));
                    pinList.pid.push_back(i);
                    inSuccess = 1;
                    break;
                }else{
                    count++;
                }
            }
            if(inSuccess == 1){
                break;
            }
        }
    }
    OneSetEdge allTapWithEdge[totalTap]; //int = tapid, vector<OneEdge> = all edge in this tap


    //input validation
    for(int i = 0; i < totalTap; i++){
        for(int j = 0; j < cluster[i].size; j++){
            tempId = cluster[i].listPID.at(j);
            //cout << "Cluster: " << i << " PIN: " << tempId << " X: " << pinList.x.at(tempId) << " Y: " << pinList.y.at(tempId) << endl;
            gridCapacity[pinList.y.at(tempId)][pinList.x.at(tempId)] += 999;
        }
        tempId = cluster[i].tapId;
        //cout << "Group Tap : " << tapList.tid.at(tempId) << " X: " << tapList.x.at(tempId) << " Y: " << tapList.y.at(tempId) << endl;
    }
    //cout << "\n\nTotal: " << pinNum << endl;
    //validation end

    //-----------------------------------------start routing----------------------------------------------------------------
    GroupOfNode nullGroup;
    nullGroup.size = 0;
    OneSetEdge nullSetEdge;
    nullSetEdge.size = 0;
    int x1 = 0;
    int x2 = 0;
    int y1 = 0;
    int y2 = 0;
    int gridArea = gridSize * gridSize;
    unsigned char forMaze[gridArea];

    //--------foreach Cluster---------
    for(int i = 0; i < totalTap; i++){
        GroupOfNode groupNode;
        GroupOfNode nextGroup;
        GroupOfNode oddNode;
        //cout << "\nIn Cluster " << i << ": " << endl;
        groupNode = nullGroup;
        oddNode = nullGroup;
        //double midX = ((double)cluster[i].maxX + cluster[i].minX)/2;
        //double midY = ((double)cluster[i].maxY + cluster[i].minY)/2;
        int midX = floor(gridSize/2);
        int midY = floor(gridSize/2);
        int tempTapX=tapList.x.at(cluster[i].tapId);
        int tempTapY=tapList.y.at(cluster[i].tapId);
        //put cluster pin into the group
        for(int j = 0; j < cluster[i].size; j++){
            groupNode.x.push_back(pinList.x.at(cluster[i].listPID.at(j)));
            groupNode.y.push_back(pinList.y.at(cluster[i].listPID.at(j)));
            groupNode.cumulatedLength.push_back(0.0);
            groupNode.size++;
        }
        //check pin into group 
        //cout << "size: " << groupNode.size << endl;
        for(int j = 0; j < groupNode.size; j++){
            //cout << "Point: " << j << " X: " << groupNode.x.at(j) << " Y: " << groupNode.y.at(j) << " CumulateLength: " << groupNode.cumulatedLength.at(j) << endl;
        }
        int oddOrEven = groupNode.size % 2;
        //int doOddConnect = 0;
        //do until RGM group size == 1
        OneSetEdge oneClusterRoute;
        oneClusterRoute.size = 0;
        nextGroup = groupNode;
        while(nextGroup.size > 1){
            groupNode = nextGroup;
            nextGroup = nullGroup;
            GroupOfEdge waitForMatch;
            waitForMatch.size = 0;
            int u, v;
            //--------------choose odd node----------------
            oddOrEven = groupNode.size % 2;
            //cout << "odd/even = " << oddOrEven << endl;
            if(oddOrEven != 0){
                //odd size of groupNode.size
                //get node which is closest to tap
                /*
                int closestIndex = 0;
                int oddMinDist = 999999;
                int oddPtDist;
                for(int j = 0; j < groupNode.size; j++){
                    oddPtDist = manhattan_distance(groupNode.x.at(j), tempTapX, groupNode.y.at(j), tempTapY);
                    if(oddPtDist <= oddMinDist){
                        closestIndex = j;
                        oddMinDist = oddPtDist;
                    }
                }
               // cout << "closest index = " << closestIndex <<endl;
                oddNode.x.push_back(groupNode.x.at(closestIndex));
                oddNode.y.push_back(groupNode.y.at(closestIndex));
                oddNode.cumulatedLength.push_back(groupNode.cumulatedLength.at(closestIndex));
                oddNode.size++;
                groupNode.x.erase(groupNode.x.begin() + closestIndex);
                groupNode.y.erase(groupNode.y.begin() + closestIndex);
                groupNode.cumulatedLength.erase(groupNode.cumulatedLength.begin() + closestIndex);
                groupNode.size--;
                */
                int oddMaxDist = 0;
                int farthestIndex = 0;
                int oddPtDist;
                for(int j = 0; j < groupNode.size; j++){
                    oddPtDist = manhattan_distance(groupNode.x.at(j), tempTapX, groupNode.y.at(j), tempTapY);
                    if(oddPtDist >= oddMaxDist){
                        farthestIndex = j;
                        oddMaxDist = oddPtDist;
                    }
                }
                oddNode.x.push_back(groupNode.x.at(farthestIndex));
                oddNode.y.push_back(groupNode.y.at(farthestIndex));
                oddNode.cumulatedLength.push_back(groupNode.cumulatedLength.at(farthestIndex));
                oddNode.size++;
                groupNode.x.erase(groupNode.x.begin() + farthestIndex);
                groupNode.y.erase(groupNode.y.begin() + farthestIndex);
                groupNode.cumulatedLength.erase(groupNode.cumulatedLength.begin() + farthestIndex);
                groupNode.size--;
                int closestIndex = 0;
                int toOddMinDist = 999999;
                int toOddPtDist;
                for(int j = 0; j < groupNode.size; j++){
                    toOddPtDist = manhattan_distance(groupNode.x.at(j), oddNode.x.at(0), groupNode.y.at(j),  oddNode.y.at(0));
                    if(toOddPtDist <= toOddMinDist){
                        closestIndex = j;
                        toOddMinDist = toOddPtDist;
                    }
                }
                oddNode.x.push_back(groupNode.x.at(closestIndex));
                oddNode.y.push_back(groupNode.y.at(closestIndex));
                oddNode.cumulatedLength.push_back(groupNode.cumulatedLength.at(closestIndex));
                oddNode.size++;
                groupNode.x.erase(groupNode.x.begin() + closestIndex);
                groupNode.y.erase(groupNode.y.begin() + closestIndex);
                groupNode.cumulatedLength.erase(groupNode.cumulatedLength.begin() + closestIndex);
                groupNode.size--;
                nextGroup = groupNode;
                groupNode = oddNode;
                oddOrEven = 0;
               // doOddConnect = 1;
            }//---------odd node end--------

            //---------add group node to waitForMatch list----------
            for(int j = 0; j < groupNode.size; j++){
                for(int k = j + 1 ; k < groupNode.size; k++){
                    waitForMatch.leftNode.push_back(j);
                    waitForMatch.rightNode.push_back(k);
                    x1 = groupNode.x.at(j);
                    y1 = groupNode.y.at(j);
                    x2 = groupNode.x.at(k);
                    y2 = groupNode.y.at(k);
                    waitForMatch.distance.push_back(manhattan_distance(x1, x2, y1, y2));
                    waitForMatch.size++;
                    //cout << "x1 = " << x1 << "  y1 = " << y1<< "  x2 = " << x2<< "  y2 = " << y2 << endl;
                }
            }
            //cout << "before matching: group node size = " << groupNode.size << " waitformatch size = " << waitForMatch.size << endl;
            //------waitForMatch insertion end-----------

            //-------perfect matching----------
            Graph G(groupNode.size);
            vector<double> cost(waitForMatch.size);
            for(int j = 0; j < waitForMatch.size; j++){
                //cout << "left = " << waitForMatch.leftNode.at(j) << " right = " << waitForMatch.rightNode.at(j) << endl;
                u = waitForMatch.leftNode.at(j);
                v = waitForMatch.rightNode.at(j);
                G.AddEdge(u, v);
                cost[G.GetEdgeIndex(u, v)] = waitForMatch.distance.at(j);
            }
            Matching M(G);
            //cout << "after matching: " << endl;
            pair<list<int>, double> solution = M.SolveMinimumCostPerfectMatching(cost);
            //cout << "after solution" << endl;
            list<int> matching = solution.first;
            int obj = solution.second;

            //cout << "Optimal matching cost: " << obj << endl;
            //cout << "Edges in the matching:" << endl;
            //---------perfect matching end---------
            int newX, newY;
            OneSetEdge oneRoute;

            //-------------foreach matched node, do routing----------------
            for(list<int>::iterator it = matching.begin(); it != matching.end(); it++)
            {
             //   cout << "In pair: " << endl;
                pair<int, int> e = G.GetEdge( *it );
                //route e.first and e.end
                printf("0: ef=%d, es=%d\n", e.first,e.second);
                int firstX = groupNode.x.at(e.first);
                int firstY = groupNode.y.at(e.first);
                int secondX = groupNode.x.at(e.second);
                int secondY = groupNode.y.at(e.second);
                printf("1: fx=%d, fy=%d, sx=%d, sy=%d\n", firstX,firstY,secondX,secondY);
                int s_pt1X = firstX;
                int s_pt1Y = secondY;
                int s_pt2X = secondX;
                int s_pt2Y = firstY;
                //capacity first, then check 2 steiner point to mid distance, choose longer steiner point
                int s_pt1Dist = manhattan_distance(s_pt1X, midX, s_pt1Y, midY);
                int s_pt2Dist = manhattan_distance(s_pt2X, midX, s_pt2Y, midY);
                int steinerX, steinerY;
                int s_pt1_Capacity = 0;
                int s_pt2_Capacity = 0;
                //s_pt1 capacity
                //from first to s_pt1 (same x), than from s_pt1 to second (same y)
                int stepY = firstY;
                int stepX = firstX;
                int pOrM = 0; // 0=pattern, 1=maze
                
                //cout << "In pair 1.1: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepY != s_pt1Y){
                    if(stepY < s_pt1Y){
                        stepY++;
                        if(stepY >= s_pt1Y){
                            //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepY--;
                        if(stepY <= s_pt1Y){
                            //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }
                    s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                }
                //cout << "In pair 1.2: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepX != secondX){
                    if(stepX != s_pt1X){
                        s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    }
                    if(stepX < secondX){
                        stepX++;
                        if(stepX >= secondX){
                            //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepX--;
                        if(stepX <= secondX){
                            //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }
                }//s_pt1 capacity end

                //s_pt2 capacity
                //from first to s_pt2 (same y), than from s_pt2 to second (same x)
                stepY = firstY;
                stepX = firstX;
                //cout << "In pair 1.3: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepX != s_pt2X){
                    if(stepX < s_pt2X){
                        stepX++;
                        if(stepX >= s_pt2X){
                             //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepX--;
                        if(stepX <= s_pt2X){
                             //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }
                    s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                }
                //cout << "In pair 1.4: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepY != secondY){
                    if(stepY != s_pt2Y){
                        s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    }
                    if(stepY < secondY){
                        stepY++;
                        if(stepY >= secondY){
                            //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepY--;
                        if(stepY <= secondY){
                            //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }
                }//s_pt2 capacity end

                //set steinerXY  **********2 steiner not valid, then do other route
                
                cout << "s1 capacity: "<<s_pt1_Capacity<<"  s2 capacity: "<<s_pt2_Capacity<<endl;
                int maze = 0; //0 = pattern, 1 = maze
                if(s_pt1_Capacity == 0){
                    if(s_pt1_Capacity == s_pt2_Capacity){
                        if(s_pt1Dist >= s_pt2Dist){
                            steinerX = s_pt1X;
                            steinerY = s_pt1Y;
                        }else{
                            steinerX = s_pt2X;
                            steinerY = s_pt2Y;
                        }
                    }else{
                        steinerX = s_pt1X;
                        steinerY = s_pt1Y;
                    }
                }else if(s_pt2_Capacity == 0){
                    steinerX = s_pt2X;
                    steinerY = s_pt2Y;
                }else{
                    maze = 1;
                    steinerX = 0;
                    steinerY = 0;
                }

                /*old version
                if(s_pt1_Capacity < s_pt2_Capacity){
                   // cout << "choose: s1"<<endl;
                    steinerX = s_pt1X;
                    steinerY = s_pt1Y;
                }else if(s_pt1_Capacity > s_pt2_Capacity){
                   // cout << "choose: s2"<<endl;
                    steinerX = s_pt2X;
                    steinerY = s_pt2Y;
                }else{
                    if(s_pt1Dist >= s_pt2Dist){
                        steinerX = s_pt1X;
                        steinerY = s_pt1Y;
                    }else{
                        steinerX = s_pt2X;
                        steinerY = s_pt2Y;
                    }
                } */
                
                
                //******two(or more) new edge form node to steiner point, (later) capacity constraint******
                //node a = (firstX, firstY), node b = (secondX, secondY)
                //cal two(or more) edge length 
                //cout << "In pair 2: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                
                oneRoute = nullSetEdge;
                int newEdgeLength = 0;
                vector<int> newEdgeLengthList;
                int mid_length = 0;
                int smallerCumulated, largerCumulated, smallPlusNew;
                if(maze == 0){
                    //pattern routing
                    //1.1 cal new edge length
                    if(firstX == secondX || firstY == secondY){
                        newEdgeLength += manhattan_distance(firstX, secondX, firstY, secondY);
                    }else{
                        newEdgeLength += manhattan_distance(firstX, steinerX, firstY, steinerY);
                        newEdgeLength += manhattan_distance(steinerX, secondX, steinerY, secondY);
                    }
                    
                    //1.2 cumulated groupNode.cumulatedLength.at(e.first) / groupNode.cumulatedLength.at(e.second)
                    //double smallerCumulated, largerCumulated, smallPlusNew;
                    if(groupNode.cumulatedLength.at(e.first) >= groupNode.cumulatedLength.at(e.second)){
                        largerCumulated = groupNode.cumulatedLength.at(e.first);
                        smallerCumulated = groupNode.cumulatedLength.at(e.second);
                    }else{
                        smallerCumulated = groupNode.cumulatedLength.at(e.first);
                        largerCumulated = groupNode.cumulatedLength.at(e.second);
                    }
                    // cout << "largerCumulate = " << largerCumulated << endl;
                    // cout << "smallerCumulate = " << smallerCumulated << endl;
                    smallPlusNew = smallerCumulated + newEdgeLength;
                        
                    //2.1 smaller cumulate + new edge length > larger cumulate, normal route, find mid point = new next node
                    //2.2 smaller cumulate + new edge length = larger cumulate, normal route, larger node = new next node
                    //2.3 smaller cumulate + new edge length < larger cumulate, need snacking
                    //double mid_length = 0;
                    if(smallPlusNew >= largerCumulated){
                        //2.1/2.2 normal route
                        //first edge(first version)
                        if(firstX == secondX || firstY == secondY){ //only horizontal/vertical
                            cx1 = firstX;
                            cy1 = firstY;
                            cx2 = secondX;
                            cy2 = secondY;
                            if(firstX == secondX){
                                if(firstY <= secondY){
                                    for(int j = firstY; j <= secondY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                    }
                                }else{
                                    for(int j = firstY; j >= secondY; j--){
                                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                    }
                                }
                            }else{
                                if(firstX <= secondX){
                                    for(int j = firstX; j <= secondX; j++){
                                        gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = firstX; j >= secondX; j--){
                                        gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                                    }
                                }
                            }
                            oneRoute.startEdgeX.push_back(cx1);
                            oneRoute.startEdgeY.push_back(cy1);
                            oneRoute.endEdgeX.push_back(cx2);
                            oneRoute.endEdgeY.push_back(cy2);
                            oneRoute.size++;
                            newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));
                        }else{ //with steiner
                            //first edge(first version)
                            //for finding next mid node 
                            cx1 = firstX;
                            cy1 = firstY;
                            cx2 = steinerX;
                            cy2 = steinerY;
                            if(firstX == steinerX){
                                if(firstY <= steinerY){
                                    for(int j = firstY; j <= steinerY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                    }
                                }else{
                                    for(int j = firstY; j >= steinerY; j--){
                                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                    }
                                }
                            }else{
                                if(firstX <= steinerX){
                                    for(int j = firstX; j <= steinerX; j++){
                                        gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = firstX; j >= steinerX; j--){
                                        gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                                    }
                                }
                            }
                            
                            
                            oneRoute.startEdgeX.push_back(cx1);
                            oneRoute.startEdgeY.push_back(cy1);
                            oneRoute.endEdgeX.push_back(cx2);
                            oneRoute.endEdgeY.push_back(cy2);
                            oneRoute.size++;
                            newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));

                            //newEdgeLength += manhattan_distance(firstX, steinerX, firstY, steinerY);
                        // newEdgeLengthList.push_back(manhattan_distance(firstX, steinerX, firstY, steinerY));
                            //second edge(first version)
                            //for finding next mid node 
                            cx1 = steinerX;
                            cy1 = steinerY;
                            cx2 = secondX;
                            cy2 = secondY;
                            if(steinerX == secondX){
                                if(steinerY <= secondY){
                                    for(int j = steinerY; j <= secondY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                    }
                                }else{
                                    for(int j = steinerY; j >= secondY; j--){
                                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                    }
                                }
                            }else{
                                if(steinerX <= secondX){
                                    for(int j = steinerX; j <= secondX; j++){
                                        gridCapacity[(int)floor(steinerY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = steinerX; j >= secondX; j--){
                                        gridCapacity[(int)floor(steinerY)][(int)floor(j)]++;
                                    }
                                }
                            }
                            
                            
                            oneRoute.startEdgeX.push_back(cx1);
                            oneRoute.startEdgeY.push_back(cy1);
                            oneRoute.endEdgeX.push_back(cx2);
                            oneRoute.endEdgeY.push_back(cy2);
                            oneRoute.size++;
                            newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));

                        }

                        mid_length = ceil((groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2);
                        //Mid point from node a = mid length - a's cumulated
                        int start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                        int leftDist = start_mid;
                        //mid point x, y = newX, newY
                        for(int j = 0; j < (int)newEdgeLengthList.size(); j++){
                            if(newEdgeLengthList.at(j) < leftDist){
                                leftDist -= newEdgeLengthList.at(j);
                            }else{ 
                                if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                    //vertical line
                                    newX = oneRoute.startEdgeX.at(j);
                                    if(oneRoute.startEdgeY.at(j) < oneRoute.endEdgeY.at(j)){
                                        //go up line
                                        newY = oneRoute.startEdgeY.at(j) + leftDist;
                                    }else{
                                        //go down line
                                        newY = oneRoute.startEdgeY.at(j) - leftDist;
                                    }
                                }else{
                                    //horizontal line
                                    newY = oneRoute.startEdgeY.at(j);
                                    if(oneRoute.startEdgeX.at(j) < oneRoute.endEdgeX.at(j)){
                                        //go right line
                                        newX = oneRoute.startEdgeX.at(j) + leftDist;
                                    }else{
                                        //go left line
                                        newX = oneRoute.startEdgeX.at(j) - leftDist;
                                    }
                                }
                                break;
                            }
                        }
                        //end smallPlusNew >= largerCumulated
                    }else{
                        //snacking
                        int startX, startY, endX, endY;
                        int snackSX, snackSY, snackEX, snackEY;
                        int upperSpace, lowerSpace, leftSpace, rightSpace;
                        int upperY, lowerY, leftX, rightX;
                        int oneSnack = 90;
                        int needSnackLength = largerCumulated - smallPlusNew;
                        int snackTimes = ceil(needSnackLength / oneSnack);
                        int upOrDown = 0; // 0 = up / 1 = down
                        int leftOrRight = 0; // 0 = left / 1 = right
                        int totalSnack = 0;
                        //int nowLeftRight = 0;
                        int oneVertical = 1;
                        int oneHorizontal = 1;
                        int wholeLeftRight = 8;
                        int wholeUpDown = 8;
                        newEdgeLength = 0.0;
                    // cout << "largerCumulated = " << largerCumulated << endl;
                    // cout << "smallPlusNew = " << smallPlusNew << endl;
                    // cout << "need snack: " << needSnackLength << endl;

                        if(firstX == secondX){
                            //vertical
                        //  cout << "vertical snack" << endl;
                            startX = firstX;
                            endX = firstX;
                            if(firstY < secondY){
                                lowerY = firstY;
                                upperY = secondY;
                            }else{
                                lowerY = secondY;
                                upperY = firstY;
                            }
                            upperSpace = c_gridSize - upperY;
                            lowerSpace = lowerY;
                            if(firstX < (c_gridSize-firstX)){
                                leftOrRight = 1; //toRight
                            }
                            if(upperSpace < lowerSpace){
                                upOrDown = 1;
                            }
                            if(upOrDown == 0){
                                startY = lowerY;
                                endY = upperY;
                                oneVertical = 1;
                            }else{
                                startY = upperY;
                                endY = lowerY;
                                oneVertical = -1;
                            }
                            
                            snackSY = startY;
                            if(leftOrRight == 1){   
                                //nowLeftRight = 1;
                                wholeLeftRight = 8;
                                //find right snack start int
                                if(startX != ceil(startX)){
                                    //snackSX = ceil(startX);
                                    snackSX = startX + 1;
                                }else{
                                    snackSX = startX + 1;
                                }
                            }else{
                                //nowLeftRight = 0;
                                wholeLeftRight = -8;
                                //find left snack start int
                                if(startX != floor(startX)){
                                    //snackSX = floor(startX);
                                    snackSX = startX - 1;
                                }else{
                                    snackSX = startX - 1;
                                }
                            }
                            oneRoute.startEdgeX.push_back(startX);
                            oneRoute.startEdgeY.push_back(startY);
                            oneRoute.endEdgeX.push_back(snackSX);
                            oneRoute.endEdgeY.push_back(snackSY);
                            oneRoute.size++;
                            needSnackLength -= manhattan_distance(startX, snackSX, startY, snackSY);
                            newEdgeLength += manhattan_distance(startX, snackSX, startY, snackSY);
                            newEdgeLengthList.push_back(manhattan_distance(startX, snackSX, startY, snackSY));

                            if(startX == snackSX){
                                if(startY <= snackSY){
                                    for(int j = startY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }else{
                                    for(int j = snackSY; j <= startY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }
                            }else{
                                if(startX <= snackSX){
                                    for(int j = startX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = snackSX; j <= startX; j++){
                                        gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                    }
                                }
                            }
                            
                            
                            //start snacking
                            snackEX = snackSX;
                            snackEY = snackSY;
                        //  cout << "start snack: " << needSnackLength << endl;
                            while(needSnackLength > 0){
                                //cout << "needSnackLength = " << needSnackLength << endl;
                                snackSX = snackEX;
                                snackSY = snackEY;
                                snackEX += wholeLeftRight;
                                snackEY = snackSY;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;

                                //double firstTest = manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                            // cout << "firstTest = " << firstTest << endl;
                                needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                                snackSX = snackEX;
                                snackSY = snackEY;
                                snackEX = snackSX;
                                snackEY = snackSY + oneVertical;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                //needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                            // newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));
                                wholeLeftRight *= -1;

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }
                            }
                        // cout << "end snack" << endl;
                            snackSX = snackEX;
                            snackSY = snackEY;
                            snackEX = endX;
                            snackEY = snackSY;
                            oneRoute.startEdgeX.push_back(snackSX);
                            oneRoute.startEdgeY.push_back(snackSY);
                            oneRoute.endEdgeX.push_back(snackEX);
                            oneRoute.endEdgeY.push_back(snackEY);
                            oneRoute.size++;
                            newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                            newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                            if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                            snackSX = snackEX;
                            snackSY = snackEY;
                            snackEX = snackSX;
                            snackEY = endY;
                            oneRoute.startEdgeX.push_back(snackSX);
                            oneRoute.startEdgeY.push_back(snackSY);
                            oneRoute.endEdgeX.push_back(snackEX);
                            oneRoute.endEdgeY.push_back(snackEY);
                            oneRoute.size++;
                            //newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                            newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                            if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                            //double mid_length;
                            mid_length = ceil((groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2);
                            //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            int start_mid;
                            int leftDist;
                            if(startY == firstY){
                                start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            }else{
                                start_mid = mid_length - groupNode.cumulatedLength.at(e.second);
                            }
                            leftDist = start_mid;
                            for(int j = 0; j < (int)newEdgeLengthList.size(); j++){
                                if(newEdgeLengthList.at(j) < leftDist){
                                    leftDist -= newEdgeLengthList.at(j);
                                }else{ 
                                    if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                        //vertical line
                                        newX = oneRoute.startEdgeX.at(j);
                                        if(oneRoute.startEdgeY.at(j) < oneRoute.endEdgeY.at(j)){
                                            //go up line
                                            newY = oneRoute.startEdgeY.at(j) + leftDist;
                                        }else{
                                            //go down line
                                            newY = oneRoute.startEdgeY.at(j) - leftDist;
                                        }
                                    }else{
                                        //horizontal line
                                        newY = oneRoute.startEdgeY.at(j);
                                        if(oneRoute.startEdgeX.at(j) < oneRoute.endEdgeX.at(j)){
                                            //go right line
                                            newX = oneRoute.startEdgeX.at(j) + leftDist;
                                        }else{
                                            //go left line
                                            newX = oneRoute.startEdgeX.at(j) - leftDist;
                                        }
                                    }
                                    break;
                                }
                            }
                        }else if(firstY == secondY){
                            //horizontal
                            //cout << "horizontal snack" << endl;
                            startY = firstY;
                            endY = firstY;
                            if(firstX < secondX){
                                leftX = firstX;
                                rightX = secondX;
                            }else{
                                leftX = secondX;
                                rightX = firstX;
                            }
                            rightSpace = c_gridSize - rightX;
                            leftSpace = leftX;
                            if(firstY > (c_gridSize-firstY)){
                                upOrDown = 1; //toDown
                            }
                            if(leftSpace < rightSpace){
                                leftOrRight = 1;
                            }
                            if(leftOrRight == 0){
                                startX = leftX;
                                endX = rightX;
                                oneHorizontal = 1;
                            }else{
                                startX = rightX;
                                endX = leftX;
                                oneHorizontal = -1;
                            }
                            
                            snackSX = startX;
                            if(upOrDown == 0){  
                                wholeUpDown = 8;
                                //find top snack start int
                                if(startY != ceil(startY)){
                                    //snackSY = ceil(startY);
                                    snackSY = startY + 1;
                                }else{
                                    snackSY = startY + 1;
                                }
                            }else{
                                //nowLeftRight = 0;
                                wholeUpDown = -8;
                                //find left snack start int
                                if(startY != floor(startY)){
                                    //snackSY = floor(startY);
                                    snackSY = startY - 1;
                                }else{
                                    snackSY = startY - 1;
                                }
                            }
                            oneRoute.startEdgeX.push_back(startX);
                            oneRoute.startEdgeY.push_back(startY);
                            oneRoute.endEdgeX.push_back(snackSX);
                            oneRoute.endEdgeY.push_back(snackSY);
                            oneRoute.size++;
                            needSnackLength -= manhattan_distance(startX, snackSX, startY, snackSY);
                            newEdgeLength += manhattan_distance(startX, snackSX, startY, snackSY);
                            newEdgeLengthList.push_back(manhattan_distance(startX, snackSX, startY, snackSY));

                            if(startX == snackSX){
                                if(startY <= snackSY){
                                    for(int j = startY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }else{
                                    for(int j = snackSY; j <= startY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }
                            }else{
                                if(startX <= snackSX){
                                    for(int j = startX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = snackSX; j <= startX; j++){
                                        gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                    }
                                }
                            }
                            
                            //start snacking
                            snackEX = snackSX;
                            snackEY = snackSY;
                            while(needSnackLength > 0){
                                snackSX = snackEX;
                                snackSY = snackEY;
                                //snackEX += wholeLeftRight;
                                snackEX = snackSX;
                                snackEY += wholeUpDown;
                                //snackEY = snackSY;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                                snackSX = snackEX;
                                snackSY = snackEY;
                                //snackEX = snackSX;
                                snackEX = snackSX + oneHorizontal;
                                snackEY = snackSY;
                                //snackEY = snackSY + oneVertical;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                //needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                //newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }
                                wholeUpDown *= -1;
                            }
                            snackSX = snackEX;
                            snackSY = snackEY;
                            //snackEX = endX;
                            //snackEY = snackSY;
                            snackEX = snackSX;
                            snackEY = endY;
                            oneRoute.startEdgeX.push_back(snackSX);
                            oneRoute.startEdgeY.push_back(snackSY);
                            oneRoute.endEdgeX.push_back(snackEX);
                            oneRoute.endEdgeY.push_back(snackEY);
                            oneRoute.size++;
                            newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                            newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                            if(snackSX == snackEX){
                                if(snackSY <= snackEY){
                                    for(int j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(int j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(int j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = snackEX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }
                            }

                            snackSX = snackEX;
                            snackSY = snackEY;
                            //snackEX = snackSX;
                            //snackEY = endY;
                            snackEX = endX;
                            snackEY = snackSY;
                            oneRoute.startEdgeX.push_back(snackSX);
                            oneRoute.startEdgeY.push_back(snackSY);
                            oneRoute.endEdgeX.push_back(snackEX);
                            oneRoute.endEdgeY.push_back(snackEY);
                            oneRoute.size++;
                            //newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                            newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                            if(snackSX == snackEX){
                                if(snackSY <= snackEY){
                                    for(int j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(int j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(int j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(int j = snackEX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }
                            }

                            mid_length = ceil((groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2);
                            //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            int start_mid;
                            int leftDist;
                            if(startX == firstX){
                                start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            }else{
                                start_mid = mid_length - groupNode.cumulatedLength.at(e.second);
                            }
                            leftDist = start_mid;
                            for(int j = 0; j < (int)newEdgeLengthList.size(); j++){
                                if(newEdgeLengthList.at(j) < leftDist){
                                    leftDist -= newEdgeLengthList.at(j);
                                }else{ 
                                    if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                        //vertical line
                                        newX = oneRoute.startEdgeX.at(j);
                                        if(oneRoute.startEdgeY.at(j) < oneRoute.endEdgeY.at(j)){
                                            //go up line
                                            newY = oneRoute.startEdgeY.at(j) + leftDist;
                                        }else{
                                            //go down line
                                            newY = oneRoute.startEdgeY.at(j) - leftDist;
                                        }
                                    }else{
                                        //horizontal line
                                        newY = oneRoute.startEdgeY.at(j);
                                        if(oneRoute.startEdgeX.at(j) < oneRoute.endEdgeX.at(j)){
                                            //go right line
                                            newX = oneRoute.startEdgeX.at(j) + leftDist;
                                        }else{
                                            //go left line
                                            newX = oneRoute.startEdgeX.at(j) - leftDist;
                                        }
                                    }
                                    break;
                                }
                            }
                        }else{
                            //link to steiner first
                            //cout << "steiner snack" << endl;
                            newEdgeLength = 0;
                            if(firstX == steinerX){
                                //first to steiner vertical
                                if(firstY < steinerY){
                                    lowerY = firstY;
                                    upperY = steinerY;
                                }else{
                                    lowerY = steinerY;
                                    upperY = firstY;
                                }
                                if(secondX < steinerX){
                                    leftX = secondX;
                                    rightX = steinerX;
                                }else{
                                    leftX = steinerX;
                                    rightX = secondX;
                                }
                            }else{
                                //first to steiner horizontal
                                if(secondY < steinerY){
                                    lowerY = secondY;
                                    upperY = steinerY;
                                }else{
                                    lowerY = steinerY;
                                    upperY = secondY;
                                }
                                if(firstX < steinerX){
                                    leftX = firstX;
                                    rightX = steinerX;
                                }else{
                                    leftX = steinerX;
                                    rightX = firstX;
                                }
                            }
                            leftSpace = leftX;
                            rightSpace = c_gridSize - rightX;
                            upperSpace = c_gridSize - upperY;
                            lowerSpace = lowerY;
                            int maxSpace = leftSpace;
                            int maxIndex = 0;
                            if(rightSpace > maxSpace){
                                maxSpace = rightSpace;
                                maxIndex = 1;
                            }
                            if(upperSpace > maxSpace){
                                maxSpace = upperSpace;
                                maxIndex = 2;
                            }
                            if(lowerSpace > maxSpace){
                                maxSpace = lowerSpace;
                                maxIndex = 3;
                            }
                            int preX = 0;
                            int preY = 0;
                            if(maxIndex == 0 || maxIndex == 1){
                                //max leftSpace / rightSpace
                                //link horizontal first
                                if(steinerX == firstX){
                                    //route first - steiner
                                    preX = firstX;
                                    preY = firstY;
                                }else{
                                    //route second - steiner
                                    preX = secondX;
                                    preY = secondY;
                                }
                            }else{
                                //max upperSpace / lowerSpace
                                //link vertical first
                                if(steinerY == firstY){
                                    //route first - steiner
                                    preX = firstX;
                                    preY = firstY;
                                }else{
                                    //route second - steiner
                                    preX = secondX;
                                    preY = secondY;
                                }
                            }
                        // cout << "maxIndex = " << maxIndex << endl;
                            
                            if(maxIndex == 0 || maxIndex == 1){
                                //max leftSpace / rightSpace
                                //cout << "vertical then horizontal snack" << endl;
                                startY = steinerY;
                                endY = steinerY;
                                if(steinerY == lowerY){
                                    upOrDown = 1; //toDown
                                }
                                if(maxIndex == 1){
                                    leftOrRight = 1;
                                }
                                if(leftOrRight == 0){
                                    startX = leftX;
                                    endX = rightX;
                                    oneHorizontal = 1;
                                }else{
                                    startX = rightX;
                                    endX = leftX;
                                    oneHorizontal = -1;
                                }
                                snackSX = startX;
                                if(upOrDown == 0){  
                                    wholeUpDown = 8;
                                    //find top snack start int
                                    if(startY != ceil(startY)){
                                        //snackSY = ceil(startY);
                                        snackSY = startY + 1;
                                    }else{
                                        snackSY = startY + 1;
                                    }
                                }else{
                                    //nowLeftRight = 0;
                                    wholeUpDown = -8;
                                    //find left snack start int
                                    if(startY != floor(startY)){
                                        //snackSY = floor(startY);
                                        snackSY = startY - 1;
                                    }else{
                                        snackSY = startY - 1;
                                    }
                                }
                            // cout << "needSnackLength before go up: " << needSnackLength << endl;
                                oneRoute.startEdgeX.push_back(startX);
                                oneRoute.startEdgeY.push_back(startY);
                                oneRoute.endEdgeX.push_back(snackSX);
                                oneRoute.endEdgeY.push_back(snackSY);
                                oneRoute.size++;
                                needSnackLength -= manhattan_distance(startX, snackSX, startY, snackSY);
                                newEdgeLength += manhattan_distance(startX, snackSX, startY, snackSY);
                                newEdgeLengthList.push_back(manhattan_distance(startX, snackSX, startY, snackSY));
                            // cout << "needSnackLength after go up: " << needSnackLength << endl;

                                if(startX == snackSX){
                                    if(startY <= snackSY){
                                        for(int j = startY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                        }
                                    }else{
                                        for(int j = snackSY; j <= startY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                        }
                                    }
                                }else{
                                    if(startX <= snackSX){
                                        for(int j = startX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackSX; j <= startX; j++){
                                            gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                        }
                                    }
                                }
                                //start snacking
                                snackEX = snackSX;
                                snackEY = snackSY;
                                while(needSnackLength > 0){
                                    snackSX = snackEX;
                                    snackSY = snackEY;
                                    //snackEX += wholeLeftRight;
                                    snackEX = snackSX;
                                    snackEY += wholeUpDown;
                                    //snackEY = snackSY;
                                    oneRoute.startEdgeX.push_back(snackSX);
                                    oneRoute.startEdgeY.push_back(snackSY);
                                    oneRoute.endEdgeX.push_back(snackEX);
                                    oneRoute.endEdgeY.push_back(snackEY);
                                    oneRoute.size++;
                                    needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                    if(snackSX == snackEX){
                                        if(snackSY <= snackEY){
                                            for(int j = snackSY; j <= snackEY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }else{
                                            for(int j = snackEY; j <= snackSY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }
                                    }else{
                                        if(snackSX <= snackEX){
                                            for(int j = snackSX; j <= snackEX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }else{
                                            for(int j = snackEX; j <= snackSX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }
                                    }

                                    snackSX = snackEX;
                                    snackSY = snackEY;
                                    //snackEX = snackSX;
                                    snackEX = snackSX + oneHorizontal;
                                    snackEY = snackSY;
                                    //snackEY = snackSY + oneVertical;
                                    oneRoute.startEdgeX.push_back(snackSX);
                                    oneRoute.startEdgeY.push_back(snackSY);
                                    oneRoute.endEdgeX.push_back(snackEX);
                                    oneRoute.endEdgeY.push_back(snackEY);
                                    oneRoute.size++;
                                    //needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                    if(snackSX == snackEX){
                                        if(snackSY <= snackEY){
                                            for(int j = snackSY; j <= snackEY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }else{
                                            for(int j = snackEY; j <= snackSY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }
                                    }else{
                                        if(snackSX <= snackEX){
                                            for(int j = snackSX; j <= snackEX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }else{
                                            for(int j = snackEX; j <= snackSX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }
                                    }
                                    wholeUpDown *= -1;
                                }
                                snackSX = snackEX;
                                snackSY = snackEY;
                                //snackEX = endX;
                                //snackEY = snackSY;
                                snackEX = snackSX;
                                snackEY = endY;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                //needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                                snackSX = snackEX;
                                snackSY = snackEY;
                                //snackEX = snackSX;
                                //snackEY = endY;
                                snackEX = endX;
                                snackEY = snackSY;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                                //oneRoute and newEdgeLengthList reorder
                                /*
                                oneSetEdge tempOneRoute = oneRoute;
                                vector<double> tempEdgeLengthList = newEdgeLengthList;
                                oneRoute = nullSetEdge;
                                newEdgeLengthList.clear();
                                if(startX == steinerX){ 
                                    for(int k = tempOneRoute.size - 1; k >= 0; k--){
                                        oneRoute.startEdgeX.push_back(tempOneRoute.startEdgeX.at(k));
                                        oneRoute.startEdgeY.push_back(tempOneRoute.startEdgeY.at(k));
                                        oneRoute.endEdgeX.push_back(tempOneRoute.endEdgeX.at(k));
                                        oneRoute.endEdgeY.push_back(tempOneRoute.endEdgeY.at(k));
                                        oneRoute.size++;
                                    // newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                        newEdgeLengthList.push_back(tempEdgeLengthList.at(k));
                                    }
                                }
                                */
                            // cout << "needSnackLength before one edge first: " << needSnackLength << endl;
                                oneRoute.startEdgeX.push_back(steinerX);
                                oneRoute.startEdgeY.push_back(steinerY);
                                oneRoute.endEdgeX.push_back(preX);
                                oneRoute.endEdgeY.push_back(preY);
                                oneRoute.size++;
                                //needSnackLength -= manhattan_distance(preX, steinerX, preY, steinerY);
                                newEdgeLength += manhattan_distance(preX, steinerX, preY, steinerY);
                                newEdgeLengthList.push_back(manhattan_distance(preX, steinerX, preY, steinerY));
                            // cout << "needSnackLength after one edge first: " << needSnackLength << endl;

                                if(preX == steinerX){
                                    if(preY <= steinerY){
                                        for(int j = preY; j <= steinerY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                        }
                                    }else{
                                        for(int j = steinerY; j <= preY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                        }
                                    }
                                }else{
                                    if(preX <= steinerX){
                                        for(int j = preX; j <= steinerX; j++){
                                            gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = steinerX; j <= startX; j++){
                                            gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                                mid_length = ceil((groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2);
                                //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                                int start_mid;
                                int leftDist;
                                if(startX == firstX){
                                    start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                                }else{
                                    start_mid = mid_length - groupNode.cumulatedLength.at(e.second);
                                }
                                leftDist = start_mid;
                                for(int j = 0; j < (int)newEdgeLengthList.size(); j++){
                                    if(newEdgeLengthList.at(j) < leftDist){
                                        leftDist -= newEdgeLengthList.at(j);
                                    }else{ 
                                        if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                            //vertical line
                                            newX = oneRoute.startEdgeX.at(j);
                                            if(oneRoute.startEdgeY.at(j) < oneRoute.endEdgeY.at(j)){
                                                //go up line
                                                newY = oneRoute.startEdgeY.at(j) + leftDist;
                                            }else{
                                                //go down line
                                                newY = oneRoute.startEdgeY.at(j) - leftDist;
                                            }
                                        }else{
                                            //horizontal line
                                            newY = oneRoute.startEdgeY.at(j);
                                            if(oneRoute.startEdgeX.at(j) < oneRoute.endEdgeX.at(j)){
                                                //go right line
                                                newX = oneRoute.startEdgeX.at(j) + leftDist;
                                            }else{
                                                //go left line
                                                newX = oneRoute.startEdgeX.at(j) - leftDist;
                                            }
                                        }
                                        break;
                                    }
                                }
                            }else{
                                //max upperSpace / lowerSpace
                            //  cout << "horizontal then vertical snack" << endl;
                                newEdgeLength = 0;
                                startX = steinerX;
                                endX = steinerX;
                                if(steinerX == rightX){
                                    leftOrRight = 1; //toRight
                                }
                                if(maxIndex == 3){
                                    upOrDown = 1;
                                }
                                if(upOrDown == 0){
                                    startY = lowerY;
                                    endY = upperY;
                                    oneVertical = 1;
                                }else{
                                    startY = upperY;
                                    endY = lowerY;
                                    oneVertical = -1;
                                }
                                
                                snackSY = startY;
                                if(leftOrRight == 1){   
                                    //nowLeftRight = 1;
                                    wholeLeftRight = 8;
                                    //find right snack start int
                                    if(startX != ceil(startX)){
                                        //snackSX = ceil(startX);
                                        snackSX = startX + 1;
                                    }else{
                                        snackSX = startX + 1;
                                    }
                                }else{
                                    //nowLeftRight = 0;
                                    wholeLeftRight = -8;
                                    //find left snack start int
                                    if(startX != floor(startX)){
                                        //snackSX = floor(startX);
                                        snackSX = startX - 1;
                                    }else{
                                        snackSX = startX - 1;
                                    }
                                }
                                oneRoute.startEdgeX.push_back(startX);
                                oneRoute.startEdgeY.push_back(startY);
                                oneRoute.endEdgeX.push_back(snackSX);
                                oneRoute.endEdgeY.push_back(snackSY);
                                oneRoute.size++;
                                needSnackLength -= manhattan_distance(startX, snackSX, startY, snackSY);
                                newEdgeLength += manhattan_distance(startX, snackSX, startY, snackSY);
                                newEdgeLengthList.push_back(manhattan_distance(startX, snackSX, startY, snackSY));

                                if(startX == snackSX){
                                    if(startY <= snackSY){
                                        for(int j = startY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                        }
                                    }else{
                                        for(int j = snackSY; j <= startY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                        }
                                    }
                                }else{
                                    if(startX <= snackSX){
                                        for(int j = startX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackSX; j <= startX; j++){
                                            gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                        }
                                    }
                                }
                                
                                
                                //start snacking
                                snackEX = snackSX;
                                snackEY = snackSY;
                            // cout << "start snack: " << needSnackLength << endl;
                                while(needSnackLength > 0){
                                    //cout << "needSnackLength = " << needSnackLength << endl;
                                    snackSX = snackEX;
                                    snackSY = snackEY;
                                    snackEX += wholeLeftRight;
                                    snackEY = snackSY;
                                    oneRoute.startEdgeX.push_back(snackSX);
                                    oneRoute.startEdgeY.push_back(snackSY);
                                    oneRoute.endEdgeX.push_back(snackEX);
                                    oneRoute.endEdgeY.push_back(snackEY);
                                    oneRoute.size++;

                                    //double firstTest = manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                // cout << "firstTest = " << firstTest << endl;
                                    needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                    if(snackSX == snackEX){
                                        if(snackSY <= snackEY){
                                            for(int j = snackSY; j <= snackEY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }else{
                                            for(int j = snackEY; j <= snackSY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }
                                    }else{
                                        if(snackSX <= snackEX){
                                            for(int j = snackSX; j <= snackEX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }else{
                                            for(int j = snackEX; j <= snackSX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }
                                    }

                                    snackSX = snackEX;
                                    snackSY = snackEY;
                                    snackEX = snackSX;
                                    snackEY = snackSY + oneVertical;
                                    oneRoute.startEdgeX.push_back(snackSX);
                                    oneRoute.startEdgeY.push_back(snackSY);
                                    oneRoute.endEdgeX.push_back(snackEX);
                                    oneRoute.endEdgeY.push_back(snackEY);
                                    oneRoute.size++;
                                // needSnackLength -= manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                    newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));
                                    wholeLeftRight *= -1;

                                    if(snackSX == snackEX){
                                        if(snackSY <= snackEY){
                                            for(int j = snackSY; j <= snackEY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }else{
                                            for(int j = snackEY; j <= snackSY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }
                                    }else{
                                        if(snackSX <= snackEX){
                                            for(int j = snackSX; j <= snackEX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }else{
                                            for(int j = snackEX; j <= snackSX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }
                                    }
                                }
                                //cout << "end snack" << endl;
                                snackSX = snackEX;
                                snackSY = snackEY;
                                snackEX = endX;
                                snackEY = snackSY;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                        if(snackSY <= snackEY){
                                            for(int j = snackSY; j <= snackEY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }else{
                                            for(int j = snackEY; j <= snackSY; j++){
                                                gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                            }
                                        }
                                    }else{
                                        if(snackSX <= snackEX){
                                            for(int j = snackSX; j <= snackEX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }else{
                                            for(int j = snackEX; j <= snackSX; j++){
                                                gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                            }
                                        }
                                    }

                                snackSX = snackEX;
                                snackSY = snackEY;
                                snackEX = snackSX;
                                snackEY = endY;
                                oneRoute.startEdgeX.push_back(snackSX);
                                oneRoute.startEdgeY.push_back(snackSY);
                                oneRoute.endEdgeX.push_back(snackEX);
                                oneRoute.endEdgeY.push_back(snackEY);
                                oneRoute.size++;
                                newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                newEdgeLengthList.push_back(manhattan_distance(snackSX, snackEX, snackSY, snackEY));

                                if(snackSX == snackEX){
                                    if(snackSY <= snackEY){
                                        for(int j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(int j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(int j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = snackEX; j <= snackSX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }
                                }
                                //oneRoute and newEdgeLengthList reorder
                                /*
                                oneSetEdge tempOneRoute = oneRoute;
                                vector<double> tempEdgeLengthList = newEdgeLengthList;
                                oneRoute = nullSetEdge;
                                newEdgeLengthList.clear();
                                if(startY == steinerY){ 
                                    for(int k = tempOneRoute.size - 1; k >= 0; k--){
                                        oneRoute.startEdgeX.push_back(tempOneRoute.startEdgeX.at(k));
                                        oneRoute.startEdgeY.push_back(tempOneRoute.startEdgeY.at(k));
                                        oneRoute.endEdgeX.push_back(tempOneRoute.endEdgeX.at(k));
                                        oneRoute.endEdgeY.push_back(tempOneRoute.endEdgeY.at(k));
                                        oneRoute.size++;
                                    // newEdgeLength += manhattan_distance(snackSX, snackEX, snackSY, snackEY);
                                        newEdgeLengthList.push_back(tempEdgeLengthList.at(k));
                                    }
                                }
                                */
                            // cout << "needSnackLength before one edge first: " << needSnackLength << endl;
                                oneRoute.startEdgeX.push_back(steinerX);
                                oneRoute.startEdgeY.push_back(steinerY);
                                oneRoute.endEdgeX.push_back(preX);
                                oneRoute.endEdgeY.push_back(preY);
                                oneRoute.size++;
                                //needSnackLength -= manhattan_distance(preX, steinerX, preY, steinerY);
                                newEdgeLength += manhattan_distance(preX, steinerX, preY, steinerY);
                                newEdgeLengthList.push_back(manhattan_distance(preX, steinerX, preY, steinerY));
                            // cout << "needSnackLength after one edge first: " << needSnackLength << endl;

                                if(preX == steinerX){
                                    if(preY <= steinerY){
                                        for(int j = preY; j <= steinerY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                        }
                                    }else{
                                        for(int j = steinerY; j <= preY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                        }
                                    }
                                }else{
                                    if(preX <= steinerX){
                                        for(int j = preX; j <= steinerX; j++){
                                            gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(int j = steinerX; j <= startX; j++){
                                            gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                        }
                                    }
                                }

                                //double mid_length;
                                mid_length = ceil((groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2);
                                //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                                int start_mid;
                                int leftDist;
                                if(startY == firstY){
                                    start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                                }else{
                                    start_mid = mid_length - groupNode.cumulatedLength.at(e.second);
                                }
                                leftDist = start_mid;
                                for(int j = 0; j < (int)newEdgeLengthList.size(); j++){
                                    if(newEdgeLengthList.at(j) < leftDist){
                                        leftDist -= newEdgeLengthList.at(j);
                                    }else{ 
                                        if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                            //vertical line
                                            newX = oneRoute.startEdgeX.at(j);
                                            if(oneRoute.startEdgeY.at(j) < oneRoute.endEdgeY.at(j)){
                                                //go up line
                                                newY = oneRoute.startEdgeY.at(j) + leftDist;
                                            }else{
                                                //go down line
                                                newY = oneRoute.startEdgeY.at(j) - leftDist;
                                            }
                                        }else{
                                            //horizontal line
                                            newY = oneRoute.startEdgeY.at(j);
                                            if(oneRoute.startEdgeX.at(j) < oneRoute.endEdgeX.at(j)){
                                                //go right line
                                                newX = oneRoute.startEdgeX.at(j) + leftDist;
                                            }else{
                                                //go left line
                                                newX = oneRoute.startEdgeX.at(j) - leftDist;
                                            }
                                        }
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }else{
                    //maze routing
                    //int gridArea = gridSize * gridSize;
                    //unsigned char forMaze[gridArea];
                    cout << "before forMaze1:" << endl;
                    int pOutBuffer[gridArea/4];
                    //int *pOutBuffer = malloc(sizeof(int) * gridArea);
                    int to2DCount = 0;
                    int toMfirstX = (int)firstX;
                    int toMfirstY = (int)firstY;
                    int toMsecondX = (int)secondX;
                    int toMsecondY = (int)secondY;
                    cout << "before forMaze2:" << endl;
                    for(int j = 0; j < gridSize; j++){
                        for(int k = 0; k < gridSize; k++){
                            if(gridCapacity[j][k] == 0){
                                forMaze[to2DCount] = 1; 
                            }else{
                                forMaze[to2DCount] = 0;
                            }
                            if(j==toMfirstY&&k==toMfirstX){
                                forMaze[to2DCount] = 1;
                            }
                            if(j==toMsecondY&&k==toMsecondX){
                                forMaze[to2DCount] = 1;
                            }
                            to2DCount++;
                           // cout << "forMaze count = " << to2DCount << endl;
                        }
                    }
                    printf("\n");
                    to2DCount = 0;
                    for(int j = 0; j < gridSize; j++){
                        for(int k = 0; k < gridSize; k++){
                           // printf("%d ", forMaze[to2DCount]);
                            to2DCount++;
                        }
                       // printf("\n");
                    }
                    
                    
                    printf("2: fx=%d, fy=%d, sx=%d, sy=%d, gridSize = %d, gridArea = %d\n", toMfirstX,toMfirstY,toMsecondX,toMsecondY,gridSize, gridArea);
                    int mazeSuccess = AStarFindPath(toMfirstX, toMfirstY, toMsecondX, toMsecondY, forMaze, gridSize, gridSize, pOutBuffer , gridArea/4);
                    if(mazeSuccess == -1){
                        printf("no path from (%d, %d) to (%d, %d)\n", toMfirstX, toMfirstY, toMsecondX, toMsecondY);

                    }else{
                        printf("Maze success from (%d, %d) to (%d, %d)\n", toMfirstX, toMfirstY, toMsecondX, toMsecondY);
                        newEdgeLength = 1;
                        for(int j = 0; j < mazeSuccess - 1; j++){
                            int mFirstX = pOutBuffer[j] % gridSize;
                            int mFirstY = pOutBuffer[j] / gridSize;
                            int mSecondX = pOutBuffer[j+1] % gridSize;
                            int mSecondY = pOutBuffer[j+1] / gridSize;
                            newEdgeLength += manhattan_distance(mFirstX, mSecondX, mFirstY, mSecondY);
                        }
                        //3.2 cumulated groupNode.cumulatedLength.at(e.first) / groupNode.cumulatedLength.at(e.second)
                        if(groupNode.cumulatedLength.at(e.first) >= groupNode.cumulatedLength.at(e.second)){
                            largerCumulated = groupNode.cumulatedLength.at(e.first);
                            smallerCumulated = groupNode.cumulatedLength.at(e.second);
                        }else{
                            smallerCumulated = groupNode.cumulatedLength.at(e.first);
                            largerCumulated = groupNode.cumulatedLength.at(e.second);
                        }
                        // cout << "largerCumulate = " << largerCumulated << endl;
                        // cout << "smallerCumulate = " << smallerCumulated << endl;
                        smallPlusNew = smallerCumulated + newEdgeLength;
                        //4.1 smaller cumulate + new edge length > larger cumulate, normal route, find mid point = new next node
                        //4.2 smaller cumulate + new edge length = larger cumulate, normal route, larger node = new next node
                        //4.3 smaller cumulate + new edge length < larger cumulate, need snacking
                        if(smallPlusNew >= largerCumulated){
                            //no snack
                            int endOneEdge = 0;
                            int vOrH = 0; //0=v,1=h
                            int msX = 0;
                            int msY = 0;
                            int meX = 0;
                            int meY = 0;

                            for(int j = -1; j < mazeSuccess - 1; j++){
                                int mFirstX;
                                int mFirstY;
                                int mSecondX;
                                int mSecondY;
                                if(j==-1){
                                    mFirstX = toMfirstX;
                                    mFirstY = toMfirstY;
                                    mSecondX = pOutBuffer[j+1] % gridSize;
                                    mSecondY = pOutBuffer[j+1] / gridSize;
                                    gridCapacity[mFirstY][mFirstX]++;
                                    if(mFirstX == mSecondX){
                                        vOrH = 0;
                                    }else{
                                        vOrH = 1;
                                    }
                                    msX = mFirstX;
                                    msY = mFirstY;
                                    meX = mSecondX;
                                    meY = mSecondY;
                                    printf("start forming edge: msx:%d msy:%d mex:%d mey:%d\n",msX,msY,meX,meY);
                                }else{
                                    mFirstX = pOutBuffer[j] % gridSize;
                                    mFirstY = pOutBuffer[j] / gridSize;
                                    mSecondX = pOutBuffer[j+1] % gridSize;
                                    mSecondY = pOutBuffer[j+1] / gridSize;
                                }
                                gridCapacity[mSecondY][mSecondX]++;
                                
                                if(vOrH == 0){
                                    if(mFirstX != mSecondX){
                                        //vertical end edge and to horizontal
                                        oneRoute.startEdgeX.push_back(msX);
                                        oneRoute.startEdgeY.push_back(msY);
                                        oneRoute.endEdgeX.push_back(meX);
                                        oneRoute.endEdgeY.push_back(meY);
                                        oneRoute.size++;
                                        newEdgeLengthList.push_back(manhattan_distance(msX, meX, msY, meY));
                                        cout << "vertical" << endl;
                                        printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,meX,meY);
                                        msX = mFirstX;
                                        msY = mFirstY;
                                        meX = mSecondX;
                                        meY = mSecondY;
                                        vOrH = 1;
                                    }else{
                                        //still vertical, change end xy
                                        meX = mSecondX;
                                        meY = mSecondY;
                                        //printf("still vertical edge: msx:%d msy:%d mex:%d mey:%d\n",msX,msY,meX,meY);
                                    }
                                }else{
                                    if(mFirstY != mSecondY){
                                        //horizontal end edge and to vertical
                                        oneRoute.startEdgeX.push_back(msX);
                                        oneRoute.startEdgeY.push_back(msY);
                                        oneRoute.endEdgeX.push_back(meX);
                                        oneRoute.endEdgeY.push_back(meY);
                                        oneRoute.size++;
                                        newEdgeLengthList.push_back(manhattan_distance(msX, meX, msY, meY));
                                        cout << "horizontal" << endl;
                                        printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,meX,meY);
                                        msX = mFirstX;
                                        msY = mFirstY;
                                        meX = mSecondX;
                                        meY = mSecondY;
                                        vOrH = 0;
                                    }else{
                                        //still horizontal, change end xy
                                        meX = mSecondX;
                                        meY = mSecondY;
                                        //printf("still horizontal edge: msx:%d msy:%d mex:%d mey:%d\n",msX,msY,meX,meY);
                                    }
                                }
                                if(j == mazeSuccess - 2){
                                    oneRoute.startEdgeX.push_back(msX);
                                    oneRoute.startEdgeY.push_back(msY);
                                    oneRoute.endEdgeX.push_back(mSecondX);
                                    oneRoute.endEdgeY.push_back(mSecondY);
                                    oneRoute.size++;
                                    newEdgeLengthList.push_back(manhattan_distance(msX, mSecondX, msY, mSecondY));
                                    cout << "j = mazeS - 2" << endl;
                                    printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,mSecondX,mSecondY);
                                    break;
                                }
                                //end smallPlusNew >= largerCumulated
                            }
                            mid_length = ceil((groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2);
                            //Mid point from node a = mid length - a's cumulated
                            int start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            int leftDist = start_mid;
                            //mid point x, y = newX, newY
                            for(int j = 0; j < (int)newEdgeLengthList.size(); j++){
                                if(newEdgeLengthList.at(j) < leftDist){
                                    leftDist -= newEdgeLengthList.at(j);
                                }else{ 
                                    if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                        //vertical line
                                        newX = oneRoute.startEdgeX.at(j);
                                        if(oneRoute.startEdgeY.at(j) < oneRoute.endEdgeY.at(j)){
                                            //go up line
                                            newY = oneRoute.startEdgeY.at(j) + leftDist;
                                        }else{
                                            //go down line
                                            newY = oneRoute.startEdgeY.at(j) - leftDist;
                                        }
                                    }else{
                                        //horizontal line
                                        newY = oneRoute.startEdgeY.at(j);
                                        if(oneRoute.startEdgeX.at(j) < oneRoute.endEdgeX.at(j)){
                                            //go right line
                                            newX = oneRoute.startEdgeX.at(j) + leftDist;
                                        }else{
                                            //go left line
                                            newX = oneRoute.startEdgeX.at(j) - leftDist;
                                        }
                                    }
                                    break;
                                }
                            }
                        }else{
                            //snack
                            cout << "need snack"<<endl;
                        }
                    }
                }
                
                printf("newX = %d, nexY = %d, mid_length = %d",newX,newY,mid_length);
                nextGroup.x.push_back(newX);
                nextGroup.y.push_back(newY);
                nextGroup.cumulatedLength.push_back(mid_length);
                nextGroup.size++;

               // cout << e.first << " (" << firstX << " " << firstY << ")" << e.second << " (" << secondX << " " << secondY << ")" << endl;
                for(int j = 0; j < oneRoute.size; j++){
                    oneClusterRoute.startEdgeX.push_back(oneRoute.startEdgeX.at(j));
                    oneClusterRoute.startEdgeY.push_back(oneRoute.startEdgeY.at(j));
                    oneClusterRoute.endEdgeX.push_back(oneRoute.endEdgeX.at(j));
                    oneClusterRoute.endEdgeY.push_back(oneRoute.endEdgeY.at(j));
                    oneClusterRoute.size++;
                }
            }//-----------one perfect matching route end----------
            
           // cout << "nextGroup size = " << nextGroup.size << endl;
            for(int j = 0; j < nextGroup.size; j++){
              //  cout << "next node " << j << ":  x = " << nextGroup.x.at(j) << "  y = " << nextGroup.y.at(j) << "  cumulated = " << nextGroup.cumulatedLength.at(j) << endl;
            }
            /*
            oddOrEven = nextGroup.size % 2;
            if(oddOrEven != 0 && oddNode.size > 0){
                nextGroup.x.push_back(oddNode.x.at(0));
                nextGroup.y.push_back(oddNode.y.at(0));
                nextGroup.cumulatedLength.push_back(oddNode.cumulatedLength.at(0));
                nextGroup.size++;
                oddNode.x.erase(oddNode.x.begin());
                oddNode.y.erase(oddNode.y.begin());
                oddNode.cumulatedLength.erase(oddNode.cumulatedLength.begin());
                oddNode.size--;
                //doOddConnect = 0;
                //cout << "odd to last node" << endl;
            }*/
            while(oddNode.size > 0){
                oddNode.x.erase(oddNode.x.begin());
                oddNode.y.erase(oddNode.y.begin());
                oddNode.cumulatedLength.erase(oddNode.cumulatedLength.begin());
                oddNode.size--;
            }
            /*
            if(nextGroup.size == 1 && doOddConnect == 1){
                nextGroup.x.push_back(oddNode.x.at(0));
                nextGroup.y.push_back(oddNode.y.at(0));
                nextGroup.cumulatedLength.push_back(oddNode.cumulatedLength.at(0));
                nextGroup.size++;
                doOddConnect = 0;
                //cout << "odd to last node" << endl;
            }*/
        }//end recursion part
        //link nextGroup at 0 to tap
       // cout << "do last to tap" << endl;
       


        int firstX = nextGroup.x.at(0);
        int firstY = nextGroup.y.at(0);
        int secondX = tapList.x.at(cluster[i].tapId);
        int secondY = tapList.y.at(cluster[i].tapId);
        int s_pt1X = firstX;
        int s_pt1Y = secondY;
        int s_pt2X = secondX;
        int s_pt2Y = firstY;
        int s_pt1Dist = manhattan_distance(s_pt1X, midX, s_pt1Y, midY);
        int s_pt2Dist = manhattan_distance(s_pt2X, midX, s_pt2Y, midY);
        int steinerX, steinerY;
        int s_pt1_Capacity = 0;
        int s_pt2_Capacity = 0;
        //s_pt1 capacity
        //from first to s_pt1 (same x), than from s_pt1 to second (same y)
        int stepY = firstY;
        int stepX = firstX;
        while(stepY != s_pt1Y){
            if(stepY < s_pt1Y){
                stepY++;
                if(stepY >= s_pt1Y){
                    //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }else{
                stepY--;
                if(stepY <= s_pt1Y){
                    //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }
            s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
        }
        //cout << "In pair 1.2: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
        while(stepX != secondX){
            if(stepX != s_pt1X){
                s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
            }
            if(stepX < secondX){
                stepX++;
                if(stepX >= secondX){
                    //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }else{
                stepX--;
                if(stepX <= secondX){
                    //s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }
        }//s_pt1 capacity end

        //s_pt2 capacity
        //from first to s_pt2 (same y), than from s_pt2 to second (same x)
        stepY = firstY;
        stepX = firstX;
        //cout << "In pair 1.3: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
        while(stepX != s_pt2X){
            if(stepX < s_pt2X){
                stepX++;
                if(stepX >= s_pt2X){
                        //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }else{
                stepX--;
                if(stepX <= s_pt2X){
                        //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }
            s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
        }
        //cout << "In pair 1.4: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
        while(stepY != secondY){
            if(stepY != s_pt2Y){
                s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
            }
            if(stepY < secondY){
                stepY++;
                if(stepY >= secondY){
                    //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }else{
                stepY--;
                if(stepY <= secondY){
                    //s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                    break;
                }
            }
        }//s_pt2 capacity end

        //set steinerXY  **********2 steiner not valid, then do other route
        
        cout << "s1 capacity: "<<s_pt1_Capacity<<"  s2 capacity: "<<s_pt2_Capacity<<endl;
        int maze = 0; //0 = pattern, 1 = maze
        if(s_pt1_Capacity == 0){
            if(s_pt1_Capacity == s_pt2_Capacity){
                if(s_pt1Dist >= s_pt2Dist){
                    steinerX = s_pt1X;
                    steinerY = s_pt1Y;
                }else{
                    steinerX = s_pt2X;
                    steinerY = s_pt2Y;
                }
            }else{
                steinerX = s_pt1X;
                steinerY = s_pt1Y;
            }
        }else if(s_pt2_Capacity == 0){
            steinerX = s_pt2X;
            steinerY = s_pt2Y;
        }else{
            maze = 1;
            steinerX = 0;
            steinerY = 0;
        }
        /*
        while(stepY != s_pt1Y){
            if(stepY < s_pt1Y){
                stepY++;
            }else{
                stepY--;
            }
            s_pt1_Capacity += gridCapacity[stepY][stepX];
        }
        while(stepX != secondX){
            if(stepX != s_pt1X){
                s_pt1_Capacity += gridCapacity[stepY][stepX];
            }
            if(stepX < secondX){
                stepX++;
            }else{
                stepX--;
            }
        }//s_pt1 capacity end

        //s_pt2 capacity
        //from first to s_pt2 (same y), than from s_pt2 to second (same x)
        stepY = firstY;
        stepX = firstX;
        while(stepX != s_pt2X){
            if(stepX < s_pt2X){
                stepX++;
            }else{
                stepX--;
            }
            s_pt2_Capacity += gridCapacity[stepY][stepX];
        }
        while(stepY != secondY){
            if(stepY != s_pt2Y){
                s_pt2_Capacity += gridCapacity[stepY][stepX];
            }
            if(stepY < secondY){
                stepY++;
            }else{
                stepY--;
            }
        }//s_pt2 capacity end

        //set steinerXY  **********2 steiner not valid, then do other route
        if(s_pt1_Capacity < s_pt2_Capacity){
            steinerX = s_pt1X;
            steinerY = s_pt1Y;
        }else if(s_pt1_Capacity > s_pt2_Capacity){
            steinerX = s_pt2X;
            steinerY = s_pt2Y;
        }else{
            if(s_pt1Dist >= s_pt2Dist){
                steinerX = s_pt1X;
                steinerY = s_pt1Y;
            }else{
                steinerX = s_pt2X;
                steinerY = s_pt2Y;
            }
        }
        */
/*
        if(s_pt1Dist <= s_pt2Dist){
            steinerX = s_pt1X;
            steinerY = s_pt1Y;
        }else{
            steinerX = s_pt2X;
            steinerY = s_pt2Y;
        }*/
       // cout << "steiner x = " << steinerX << "  y = " << steinerY << endl;
        //route last edges
        if(maze == 0){
            if(firstX == secondX || firstY == secondY){
                cx1 = firstX;
                cy1 = firstY;
                cx2 = secondX;
                cy2 = secondY;
                if(firstX == secondX){
                    if(firstY <= secondY){
                        for(int j = firstY; j <= secondY; j++){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }else{
                        for(int j = firstY; j >= secondY; j--){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }
                }else{
                    if(firstX <= secondX){
                        for(int j = firstX; j <= secondX; j++){
                            gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                        }
                    }else{
                        for(int j = firstX; j >= secondX; j--){
                            gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                        }
                    }
                }
                
                
                oneClusterRoute.startEdgeX.push_back(cx1);
                oneClusterRoute.startEdgeY.push_back(cy1);
                oneClusterRoute.endEdgeX.push_back(cx2);
                oneClusterRoute.endEdgeY.push_back(cy2);
                oneClusterRoute.size++;
            // newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));
            
                oneClusterRoute.startEdgeX.push_back(firstX);
                oneClusterRoute.startEdgeY.push_back(firstY);
                oneClusterRoute.endEdgeX.push_back(secondX);
                oneClusterRoute.endEdgeY.push_back(secondY);
                oneClusterRoute.size++;
                if(firstX == secondX){
                    if(firstY <= secondY){
                        for(double j = firstY; j <= secondY; j++){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }else{
                        for(double j = secondY; j <= firstY; j++){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }
                }else{
                    if(firstX <= secondX){
                        for(double j = firstX; j <= secondX; j++){
                            gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                        }
                    }else{
                        for(double j = secondX; j <= firstX; j++){
                            gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                        }
                    }
                }
                
            }else{
                cx1 = firstX;
                cy1 = firstY;
                cx2 = steinerX;
                cy2 = steinerY;
                if(firstX == steinerX){
                    if(firstY <= steinerY){
                        for(int j = firstY; j <= steinerY; j++){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }else{
                        for(int j = firstY; j >= steinerY; j--){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }
                }else{
                    if(firstX <= steinerX){
                        for(int j = firstX; j <= steinerX; j++){
                            gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                        }
                    }else{
                        for(int j = firstX; j >= steinerX; j--){
                            gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                        }
                    }
                }
                
                
                oneClusterRoute.startEdgeX.push_back(cx1);
                oneClusterRoute.startEdgeY.push_back(cy1);
                oneClusterRoute.endEdgeX.push_back(cx2);
                oneClusterRoute.endEdgeY.push_back(cy2);
                oneClusterRoute.size++;
                //newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));

                cx1 = steinerX;
                cy1 = steinerY;
                cx2 = secondX;
                cy2 = secondY;
                if(steinerX == secondX){
                    if(steinerY <= secondY){
                        for(int j = steinerY; j <= secondY; j++){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }else{
                        for(int j = steinerY; j >= secondY; j--){
                            gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                        }
                    }
                }else{
                    if(steinerX <= secondX){
                        for(int j = steinerX; j <= secondX; j++){
                            gridCapacity[(int)floor(steinerY)][(int)floor(j)]++;
                        }
                    }else{
                        for(int j = steinerX; j >= secondX; j--){
                            gridCapacity[(int)floor(steinerY)][(int)floor(j)]++;
                        }
                    }
                }
                
                
                oneClusterRoute.startEdgeX.push_back(cx1);
                oneClusterRoute.startEdgeY.push_back(cy1);
                oneClusterRoute.endEdgeX.push_back(cx2);
                oneClusterRoute.endEdgeY.push_back(cy2);
                oneClusterRoute.size++;
            }
        }else{
            int gridArea2 = gridSize * gridSize;
            unsigned char forMaze2[gridArea2];
            int pOutBuffer2[gridArea2/4];
            int to2DCount2 = 0;
            int toMfirstX2 = nextGroup.x.at(0);
            int toMfirstY2 = nextGroup.y.at(0);
            int toMsecondX2 = tapList.x.at(cluster[i].tapId);;
            int toMsecondY2 = tapList.y.at(cluster[i].tapId);
            for(int j = 0; j < gridSize; j++){
                for(int k = 0; k < gridSize; k++){
                    if(gridCapacity[j][k] == 0){
                        forMaze2[to2DCount2] = 1; 
                    }else{
                        forMaze2[to2DCount2] = 0;
                    }
                    if(j==toMfirstY2&&k==toMfirstX2){
                        forMaze2[to2DCount2] = 1;
                    }
                    if(j==toMsecondY2&&k==toMsecondX2){
                        forMaze2[to2DCount2] = 1;
                    }
                    to2DCount2++;
                }
            }
            printf("\n");
            to2DCount2 = 0;
            for(int j = 0; j < gridSize; j++){
                for(int k = 0; k < gridSize; k++){
                    //printf("%d ", forMaze2[to2DCount2]);
                    if(j==toMfirstY2&&k==toMfirstX2){
                        printf("j=%d, k=%d, %d \n", j,k,forMaze2[to2DCount2]);
                    }
                    if(j==toMsecondY2&&k==toMsecondX2){
                        printf("j=%d, k=%d, %d \n", j,k,forMaze2[to2DCount2]);
                    }
                    to2DCount2++;
                }
                // printf("\n");
            }
            printf("2: fx=%d, fy=%d, sx=%d, sy=%d, gridSize = %d, gridArea = %d\n", toMfirstX2,toMfirstY2,toMsecondX2,toMsecondY2,gridSize, gridArea2);
            int mazeSuccess2 = AStarFindPath(toMfirstX2, toMfirstY2, toMsecondX2, toMsecondY2, forMaze2, gridSize, gridSize, pOutBuffer2, gridArea2);
            if(mazeSuccess2 == -1){
                printf("no path from (%d, %d) to (%d, %d)\n", toMfirstX2, toMfirstY2, toMsecondX2, toMsecondY2);

            }else{
                printf("Maze success from (%d, %d) to (%d, %d)\n", toMfirstX2, toMfirstY2, toMsecondX2, toMsecondY2);
                int endOneEdge2 = 0;
                int vOrH2 = 0; //0=v,1=h
                int msX2 = 0;
                int msY2 = 0;
                int meX2 = 0;
                int meY2 = 0;

                for(int j = -1; j < mazeSuccess2 - 1; j++){
                    int mFirstX2;
                    int mFirstY2;
                    int mSecondX2;
                    int mSecondY2;
                    if(j==-1){
                        mFirstX2 = toMfirstX2;
                        mFirstY2 = toMfirstY2;
                        mSecondX2 = pOutBuffer2[j+1] % gridSize;
                        mSecondY2 = pOutBuffer2[j+1] / gridSize;
                        gridCapacity[mFirstY2][mFirstX2]++;
                        if(mFirstX2 == mSecondX2){
                            vOrH2 = 0;
                        }else{
                            vOrH2 = 1;
                        }
                        msX2 = mFirstX2;
                        msY2 = mFirstY2;
                        meX2 = mSecondX2;
                        meY2 = mSecondY2;
                        printf("start forming edge: msx:%d msy:%d mex:%d mey:%d\n",msX2,msY2,meX2,meY2);
                    }else{
                        mFirstX2 = pOutBuffer2[j] % gridSize;
                        mFirstY2 = pOutBuffer2[j] / gridSize;
                        mSecondX2 = pOutBuffer2[j+1] % gridSize;
                        mSecondY2 = pOutBuffer2[j+1] / gridSize;
                    }
                    gridCapacity[mSecondY2][mSecondX2]++;
                    
                    if(vOrH2 == 0){
                        if(mFirstX2 != mSecondX2){
                            //vertical end edge and to horizontal
                            oneClusterRoute.startEdgeX.push_back(msX2);
                            oneClusterRoute.startEdgeY.push_back(msY2);
                            oneClusterRoute.endEdgeX.push_back(meX2);
                            oneClusterRoute.endEdgeY.push_back(meY2);
                            oneClusterRoute.size++;
                            //newEdgeLengthList.push_back(manhattan_distance(msX2, meX2, msY2, meY2));
                            cout << "vertical" << endl;
                            printf("edge:(%d,%d) to (%d,%d)\n", msX2,msY2,meX2,meY2);
                            msX2 = mFirstX2;
                            msY2 = mFirstY2;
                            meX2 = mSecondX2;
                            meY2 = mSecondY2;
                            vOrH2 = 1;
                        }else{
                            //still vertical, change end xy
                            meX2 = mSecondX2;
                            meY2 = mSecondY2;
                            //printf("still vertical edge: msx:%d msy:%d mex:%d mey:%d\n",msX2,msY2,meX2,meY2);
                        }
                    }else{
                        if(mFirstY2 != mSecondY2){
                            //horizontal end edge and to vertical
                            oneClusterRoute.startEdgeX.push_back(msX2);
                            oneClusterRoute.startEdgeY.push_back(msY2);
                            oneClusterRoute.endEdgeX.push_back(meX2);
                            oneClusterRoute.endEdgeY.push_back(meY2);
                            oneClusterRoute.size++;
                            //newEdgeLengthList.push_back(manhattan_distance(msX2, meX2, msY2, meY2));
                            cout << "horizontal" << endl;
                            printf("edge:(%d,%d) to (%d,%d)\n", msX2,msY2,meX2,meY2);
                            msX2 = mFirstX2;
                            msY2 = mFirstY2;
                            meX2 = mSecondX2;
                            meY2 = mSecondY2;
                            vOrH2 = 0;
                        }else{
                            //still horizontal, change end xy
                            meX2 = mSecondX2;
                            meY2 = mSecondY2;
                            //printf("still horizontal edge: msx:%d msy:%d mex:%d mey:%d\n",msX2,msY2,meX2,meY2);
                        }
                    }
                    if(j == mazeSuccess2 - 2){
                        oneClusterRoute.startEdgeX.push_back(msX2);
                        oneClusterRoute.startEdgeY.push_back(msY2);
                        oneClusterRoute.endEdgeX.push_back(mSecondX2);
                        oneClusterRoute.endEdgeY.push_back(mSecondY2);
                        oneClusterRoute.size++;
                        //newEdgeLengthList.push_back(manhattan_distance(msX2, mSecondX2, msY2, mSecondY2));
                        cout << "j = mazeS - 2" << endl;
                        printf("edge:(%d,%d) to (%d,%d)\n", msX2,msY2,mSecondX2,mSecondY2);
                        break;
                    }
                    //end smallPlusNew >= largerCumulated
                }
            }
        }
        
        
        //print edge
        //cout << "cluster 0 edges: size = " << oneClusterRoute.size << endl;

        for(int j = 0; j < oneClusterRoute.size; j++){
          //  cout << "EDGE " << oneClusterRoute.startEdgeX.at(j) << " " << oneClusterRoute.startEdgeY.at(j) << " " << oneClusterRoute.endEdgeX.at(j) << " " << oneClusterRoute.endEdgeY.at(j) << " " << endl;
        }
        allTapWithEdge[cluster[i].tapId] = oneClusterRoute;
    }//one cluster route end
    
    FILE * out_file = fopen(argv[4], "w");
    for(int i = 0; i < totalTap; i++){
        int targetCluster = 0;
        for(int j = 0; j < totalTap; j++){
            if(cluster[j].tapId == i){
                targetCluster = j;
                break;
            }
        }
        fprintf(out_file, "TAP %d\n", i);
        fprintf(out_file, "PINS %d\n", cluster[targetCluster].size);
        for (int j = 0; j < cluster[targetCluster].size; j++) {
            // printf("PIN %d\n", tapPin[i][j]);
            fprintf(out_file, "PIN %d\n", cluster[targetCluster].listPID.at(j));
        }
        fprintf(out_file, "ROUTING %d\n", allTapWithEdge[i].size);
        for(int j = 0; j < allTapWithEdge[i].size; j++){
            fprintf(out_file, "EDGE %d %d %d %d\n", allTapWithEdge[i].startEdgeX.at(j), allTapWithEdge[i].startEdgeY.at(j), allTapWithEdge[i].endEdgeX.at(j), allTapWithEdge[i].endEdgeY.at(j));
            totalWireLength += manhattan_distance(allTapWithEdge[i].startEdgeX.at(j), allTapWithEdge[i].endEdgeX.at(j), allTapWithEdge[i].startEdgeY.at(j), allTapWithEdge[i].endEdgeY.at(j));
        }
    }
    fclose(out_file);
    cout << "\nprogram end\n";
    auto endTime = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(endTime-startTime);
    cout << "runtime: "<< (double)duration.count()/1000000<<"s"<<endl;
    cout << "totalWireLength = " << totalWireLength << endl;
    return 0;
}