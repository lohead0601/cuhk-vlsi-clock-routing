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
    vector<double> x;
    vector<double> y;
    vector<double> cumulatedLength;
    int size;
};

struct groupOfEdge{
    vector<int> leftNode;
    vector<int> rightNode;
    vector<double> distance;
    int size;
};

struct oneSetEdge{
    vector<double> startEdgeX;
    vector<double> startEdgeY;
    vector<double> endEdgeX;
    vector<double> endEdgeY;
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

double manhattan_distance(const double x1, const double x2, const double y1, const double y2)
{
    double distance;
    double x_dif, y_dif;
    x_dif = x2 - x1;
    y_dif = y2 - y1;
    if(x_dif < 0)
        x_dif = -x_dif;
    if(y_dif < 0)
        y_dif = -y_dif;
    distance = x_dif + y_dif;
    return distance;
}

int edgeInSet(OneSetEdge &setOfEdges, double startX, double startY, double endX, double endY, vector<double> &setLength){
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
    double totalWireLength = 0;

    Cluster cluster[MAX_CLUSTER];
    vector<int> pinListX;
    vector<int> pinListY;
    AllPin pinList;
    AllTap tapList;

    double cx1 = 0;
    double cx2 = 0;
    double cy1 = 0;
    double cy2 = 0;
    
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
    double x1 = 0;
    double x2 = 0;
    double y1 = 0;
    double y2 = 0;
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
        double midX = gridSize/2;
        double midY = gridSize/2;
        double tempTapX=(double)tapList.x.at(cluster[i].tapId);
        double tempTapY=(double)tapList.y.at(cluster[i].tapId);
        //put cluster pin into the group
        for(int j = 0; j < cluster[i].size; j++){
            groupNode.x.push_back((double)pinList.x.at(cluster[i].listPID.at(j)));
            groupNode.y.push_back((double)pinList.y.at(cluster[i].listPID.at(j)));
            groupNode.cumulatedLength.push_back(0.0);
            groupNode.size++;
        }
        //check pin into group 
        //cout << "size: " << groupNode.size << endl;
        for(int j = 0; j < groupNode.size; j++){
          //  cout << "Point: " << j << " X: " << groupNode.x.at(j) << " Y: " << groupNode.y.at(j) << " CumulateLength: " << groupNode.cumulatedLength.at(j) << endl;
        }
        double oddOrEven = groupNode.size % 2;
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
                int closestIndex = 0;
                double oddMinDist = 999999;
                double oddPtDist;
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
            double obj = solution.second;

            //cout << "Optimal matching cost: " << obj << endl;
            //cout << "Edges in the matching:" << endl;
            //---------perfect matching end---------
            double newX, newY;
            OneSetEdge oneRoute;

            //-------------foreach matched node, do routing----------------
            for(list<int>::iterator it = matching.begin(); it != matching.end(); it++)
            {
             //   cout << "In pair: " << endl;
                pair<int, int> e = G.GetEdge( *it );
                //route e.first and e.end
                double firstX = groupNode.x.at(e.first);
                double firstY = groupNode.y.at(e.first);
                double secondX = groupNode.x.at(e.second);
                double secondY = groupNode.y.at(e.second);
                double s_pt1X = firstX;
                double s_pt1Y = secondY;
                double s_pt2X = secondX;
                double s_pt2Y = firstY;
                //capacity first, then check 2 steiner point to mid distance, choose longer steiner point
                double s_pt1Dist = manhattan_distance(s_pt1X, midX, s_pt1Y, midY);
                double s_pt2Dist = manhattan_distance(s_pt2X, midX, s_pt2Y, midY);
                double steinerX, steinerY;
                int s_pt1_Capacity = 0;
                int s_pt2_Capacity = 0;
                //s_pt1 capacity
                //from first to s_pt1 (same x), than from s_pt1 to second (same y)
                double stepY = firstY;
                double stepX = firstX;
                int pOrM = 0; // 0=pattern, 1=maze
                
                //cout << "In pair 1.1: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepY != s_pt1Y){
                    if(stepY < s_pt1Y){
                        stepY++;
                        if(stepY >= s_pt1Y){
                            s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepY--;
                        if(stepY <= s_pt1Y){
                            s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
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
                            s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepX--;
                        if(stepX <= secondX){
                            s_pt1_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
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
                             s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepX--;
                        if(stepX <= s_pt2X){
                             s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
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
                            s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }else{
                        stepY--;
                        if(stepY <= secondY){
                            s_pt2_Capacity += gridCapacity[(int)floor(stepY)][(int)floor(stepX)];
                            break;
                        }
                    }
                }//s_pt2 capacity end

                //set steinerXY  **********2 steiner not valid, then do other route
                
                //cout << "s1 capacity: "<<s_pt1_Capacity<<"  s2 capacity: "<<s_pt2_Capacity<<endl;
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
                }

                
                //******two(or more) new edge form node to steiner point, (later) capacity constraint******
                //node a = (firstX, firstY), node b = (secondX, secondY)
                //cal two(or more) edge length 
                //cout << "In pair 2: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                
                oneRoute = nullSetEdge;
                double newEdgeLength = 0.0;
                vector<double> newEdgeLengthList;
                //1.1 cal new edge length
                if(firstX == secondX || firstY == secondY){
                    newEdgeLength += manhattan_distance(firstX, secondX, firstY, secondY);
                }else{
                    newEdgeLength += manhattan_distance(firstX, steinerX, firstY, steinerY);
                    newEdgeLength += manhattan_distance(steinerX, secondX, steinerY, secondY);
                }
                //1.2 cumulated groupNode.cumulatedLength.at(e.first) / groupNode.cumulatedLength.at(e.second)
                double smallerCumulated, largerCumulated, smallPlusNew;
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
                double mid_length = 0;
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
                                for(double j = firstY; j <= secondY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                }
                            }else{
                                for(double j = firstY; j >= secondY; j--){
                                    gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                }
                            }
                        }else{
                            if(firstX <= secondX){
                                for(double j = firstX; j <= secondX; j++){
                                    gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = firstX; j >= secondX; j--){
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
                                for(double j = firstY; j <= steinerY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                }
                            }else{
                                for(double j = firstY; j >= steinerY; j--){
                                    gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                }
                            }
                        }else{
                            if(firstX <= steinerX){
                                for(double j = firstX; j <= steinerX; j++){
                                    gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = firstX; j >= steinerX; j--){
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
                                for(double j = steinerY; j <= secondY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                }
                            }else{
                                for(double j = steinerY; j >= secondY; j--){
                                    gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                                }
                            }
                        }else{
                            if(steinerX <= secondX){
                                for(double j = steinerX; j <= secondX; j++){
                                    gridCapacity[(int)floor(steinerY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = steinerX; j >= secondX; j--){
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

                    mid_length = (groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2;
                    //Mid point from node a = mid length - a's cumulated
                    double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                    double leftDist = start_mid;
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
                    double startX, startY, endX, endY;
                    double snackSX, snackSY, snackEX, snackEY;
                    double upperSpace, lowerSpace, leftSpace, rightSpace;
                    double upperY, lowerY, leftX, rightX;
                    double oneSnack = 9;
                    double needSnackLength = largerCumulated - smallPlusNew;
                    double snackTimes = ceil(needSnackLength / oneSnack);
                    int upOrDown = 0; // 0 = up / 1 = down
                    int leftOrRight = 0; // 0 = left / 1 = right
                    double totalSnack = 0;
                    //int nowLeftRight = 0;
                    double oneVertical = 0.1;
                    double oneHorizontal = 0.1;
                    double wholeLeftRight = 0.8;
                    double wholeUpDown = 0.8;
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
                        upperSpace = (double)c_gridSize - upperY;
                        lowerSpace = lowerY;
                        if(firstX < ((double)c_gridSize-firstX)){
                            leftOrRight = 1; //toRight
                        }
                        if(upperSpace < lowerSpace){
                            upOrDown = 1;
                        }
                        if(upOrDown == 0){
                            startY = lowerY;
                            endY = upperY;
                            oneVertical = 0.1;
                        }else{
                            startY = upperY;
                            endY = lowerY;
                            oneVertical = -0.1;
                        }
                        
                        snackSY = startY;
                        if(leftOrRight == 1){   
                            //nowLeftRight = 1;
                            wholeLeftRight = 0.8;
                            //find right snack start int
                            if(startX != ceil(startX)){
                                //snackSX = ceil(startX);
                                snackSX = startX + 0.1;
                            }else{
                                snackSX = startX + 0.1;
                            }
                        }else{
                            //nowLeftRight = 0;
                            wholeLeftRight = -0.8;
                            //find left snack start int
                            if(startX != floor(startX)){
                                //snackSX = floor(startX);
                                snackSX = startX - 0.1;
                            }else{
                                snackSX = startX - 0.1;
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
                                for(double j = startY; j <= snackSY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                }
                            }else{
                                for(double j = snackSY; j <= startY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                }
                            }
                        }else{
                            if(startX <= snackSX){
                                for(double j = startX; j <= snackSX; j++){
                                    gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = snackSX; j <= startX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }
                            }

                        //double mid_length;
                        mid_length = (groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2;
                        //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                        double start_mid;
                        double leftDist;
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
                        rightSpace = (double)c_gridSize - rightX;
                        leftSpace = leftX;
                        if(firstY > ((double)c_gridSize-firstY)){
                            upOrDown = 1; //toDown
                        }
                        if(leftSpace < rightSpace){
                            leftOrRight = 1;
                        }
                        if(leftOrRight == 0){
                            startX = leftX;
                            endX = rightX;
                            oneHorizontal = 0.1;
                        }else{
                            startX = rightX;
                            endX = leftX;
                            oneHorizontal = -0.1;
                        }
                        
                        snackSX = startX;
                        if(upOrDown == 0){  
                            wholeUpDown = 0.8;
                            //find top snack start int
                            if(startY != ceil(startY)){
                                //snackSY = ceil(startY);
                                snackSY = startY + 0.1;
                            }else{
                                snackSY = startY + 0.1;
                            }
                        }else{
                            //nowLeftRight = 0;
                            wholeUpDown = -0.8;
                            //find left snack start int
                            if(startY != floor(startY)){
                                //snackSY = floor(startY);
                                snackSY = startY - 0.1;
                            }else{
                                snackSY = startY - 0.1;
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
                                for(double j = startY; j <= snackSY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                }
                            }else{
                                for(double j = snackSY; j <= startY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                }
                            }
                        }else{
                            if(startX <= snackSX){
                                for(double j = startX; j <= snackSX; j++){
                                    gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = snackSX; j <= startX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                for(double j = snackSY; j <= snackEY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                }
                            }else{
                                for(double j = snackEY; j <= snackSY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                }
                            }
                        }else{
                            if(snackSX <= snackEX){
                                for(double j = snackSX; j <= snackEX; j++){
                                    gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = snackEX; j <= snackSX; j++){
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
                                for(double j = snackSY; j <= snackEY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                }
                            }else{
                                for(double j = snackEY; j <= snackSY; j++){
                                    gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                }
                            }
                        }else{
                            if(snackSX <= snackEX){
                                for(double j = snackSX; j <= snackEX; j++){
                                    gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                }
                            }else{
                                for(double j = snackEX; j <= snackSX; j++){
                                    gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                }
                            }
                        }

                        mid_length = (groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2;
                        //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                        double start_mid;
                        double leftDist;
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
                        rightSpace = (double)c_gridSize - rightX;
                        upperSpace = (double)c_gridSize - upperY;
                        lowerSpace = lowerY;
                        double maxSpace = leftSpace;
                        double maxIndex = 0;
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
                        double preX = 0;
                        double preY = 0;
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
                                oneHorizontal = 0.1;
                            }else{
                                startX = rightX;
                                endX = leftX;
                                oneHorizontal = -0.1;
                            }
                            snackSX = startX;
                            if(upOrDown == 0){  
                                wholeUpDown = 0.8;
                                //find top snack start int
                                if(startY != ceil(startY)){
                                    //snackSY = ceil(startY);
                                    snackSY = startY + 0.1;
                                }else{
                                    snackSY = startY + 0.1;
                                }
                            }else{
                                //nowLeftRight = 0;
                                wholeUpDown = -0.8;
                                //find left snack start int
                                if(startY != floor(startY)){
                                    //snackSY = floor(startY);
                                    snackSY = startY - 0.1;
                                }else{
                                    snackSY = startY - 0.1;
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
                                    for(double j = startY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }else{
                                    for(double j = snackSY; j <= startY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }
                            }else{
                                if(startX <= snackSX){
                                    for(double j = startX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackSX; j <= startX; j++){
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
                                        for(double j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(double j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(double j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(double j = snackEX; j <= snackSX; j++){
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
                                        for(double j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(double j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(double j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = preY; j <= steinerY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                    }
                                }else{
                                    for(double j = steinerY; j <= preY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                    }
                                }
                            }else{
                                if(preX <= steinerX){
                                    for(double j = preX; j <= steinerX; j++){
                                        gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = steinerX; j <= startX; j++){
                                        gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                    }
                                }
                            }

                            mid_length = (groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2;
                            //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            double start_mid;
                            double leftDist;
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
                                oneVertical = 0.1;
                            }else{
                                startY = upperY;
                                endY = lowerY;
                                oneVertical = -0.1;
                            }
                            
                            snackSY = startY;
                            if(leftOrRight == 1){   
                                //nowLeftRight = 1;
                                wholeLeftRight = 0.8;
                                //find right snack start int
                                if(startX != ceil(startX)){
                                    //snackSX = ceil(startX);
                                    snackSX = startX + 0.1;
                                }else{
                                    snackSX = startX + 0.1;
                                }
                            }else{
                                //nowLeftRight = 0;
                                wholeLeftRight = -0.8;
                                //find left snack start int
                                if(startX != floor(startX)){
                                    //snackSX = floor(startX);
                                    snackSX = startX - 0.1;
                                }else{
                                    snackSX = startX - 0.1;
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
                                    for(double j = startY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }else{
                                    for(double j = snackSY; j <= startY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(startX)]++;
                                    }
                                }
                            }else{
                                if(startX <= snackSX){
                                    for(double j = startX; j <= snackSX; j++){
                                        gridCapacity[(int)floor(startY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackSX; j <= startX; j++){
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
                                        for(double j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(double j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(double j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(double j = snackEX; j <= snackSX; j++){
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
                                        for(double j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(double j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(double j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(double j = snackEX; j <= snackSX; j++){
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
                                        for(double j = snackSY; j <= snackEY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }else{
                                        for(double j = snackEY; j <= snackSY; j++){
                                            gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                        }
                                    }
                                }else{
                                    if(snackSX <= snackEX){
                                        for(double j = snackSX; j <= snackEX; j++){
                                            gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                        }
                                    }else{
                                        for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = snackSY; j <= snackEY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }else{
                                    for(double j = snackEY; j <= snackSY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(snackSX)]++;
                                    }
                                }
                            }else{
                                if(snackSX <= snackEX){
                                    for(double j = snackSX; j <= snackEX; j++){
                                        gridCapacity[(int)floor(snackSY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = snackEX; j <= snackSX; j++){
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
                                    for(double j = preY; j <= steinerY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                    }
                                }else{
                                    for(double j = steinerY; j <= preY; j++){
                                        gridCapacity[(int)floor(j)][(int)floor(preX)]++;
                                    }
                                }
                            }else{
                                if(preX <= steinerX){
                                    for(double j = preX; j <= steinerX; j++){
                                        gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                    }
                                }else{
                                    for(double j = steinerX; j <= startX; j++){
                                        gridCapacity[(int)floor(preY)][(int)floor(j)]++;
                                    }
                                }
                            }

                            //double mid_length;
                            mid_length = (groupNode.cumulatedLength.at(e.first) + groupNode.cumulatedLength.at(e.second) + newEdgeLength)/2;
                            //double start_mid = mid_length - groupNode.cumulatedLength.at(e.first);
                            double start_mid;
                            double leftDist;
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
        double firstX = nextGroup.x.at(0);
        double firstY = nextGroup.y.at(0);
        double secondX = tapList.x.at(cluster[i].tapId);
        double secondY = tapList.y.at(cluster[i].tapId);
       // cout << "last node x = " << firstX << "  y = " << firstY << endl;
       // cout << "tap node x = " << secondX << "  y = " << secondY << endl;
        double s_pt1X = firstX;
        double s_pt1Y = secondY;
        double s_pt2X = secondX;
        double s_pt2Y = firstY;
        double s_pt1Dist = manhattan_distance(s_pt1X, midX, s_pt1Y, midY);
        double s_pt2Dist = manhattan_distance(s_pt2X, midX, s_pt2Y, midY);
        double steinerX, steinerY;
        int s_pt1_Capacity = 0;
        int s_pt2_Capacity = 0;
        //s_pt1 capacity
        //from first to s_pt1 (same x), than from s_pt1 to second (same y)
        int stepY = firstY;
        int stepX = firstX;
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
        if(firstX == secondX || firstY == secondY){
            cx1 = firstX;
            cy1 = firstY;
            cx2 = secondX;
            cy2 = secondY;
            if(firstX == secondX){
                if(firstY <= secondY){
                    for(double j = firstY; j <= secondY; j++){
                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                    }
                }else{
                    for(double j = firstY; j >= secondY; j--){
                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                    }
                }
            }else{
                if(firstX <= secondX){
                    for(double j = firstX; j <= secondX; j++){
                        gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                    }
                }else{
                    for(double j = firstX; j >= secondX; j--){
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
           /*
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
            */
        }else{
            cx1 = firstX;
            cy1 = firstY;
            cx2 = steinerX;
            cy2 = steinerY;
            if(firstX == steinerX){
                if(firstY <= steinerY){
                    for(double j = firstY; j <= steinerY; j++){
                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                    }
                }else{
                    for(double j = firstY; j >= steinerY; j--){
                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                    }
                }
            }else{
                if(firstX <= steinerX){
                    for(double j = firstX; j <= steinerX; j++){
                        gridCapacity[(int)floor(firstY)][(int)floor(j)]++;
                    }
                }else{
                    for(double j = firstX; j >= steinerX; j--){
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
                    for(double j = steinerY; j <= secondY; j++){
                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                    }
                }else{
                    for(double j = steinerY; j >= secondY; j--){
                        gridCapacity[(int)floor(j)][(int)floor(firstX)]++;
                    }
                }
            }else{
                if(steinerX <= secondX){
                    for(double j = steinerX; j <= secondX; j++){
                        gridCapacity[(int)floor(steinerY)][(int)floor(j)]++;
                    }
                }else{
                    for(double j = steinerX; j >= secondX; j--){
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

        //print edge
        //cout << "cluster 0 edges: size = " << oneClusterRoute.size << endl;

        for(int j = 0; j < oneClusterRoute.size; j++){
          //  cout << "EDGE " << oneClusterRoute.startEdgeX.at(j) << " " << oneClusterRoute.startEdgeY.at(j) << " " << oneClusterRoute.endEdgeX.at(j) << " " << oneClusterRoute.endEdgeY.at(j) << " " << endl;
        }
        allTapWithEdge[cluster[i].tapId] = oneClusterRoute;
    }//one cluster route end

    /*inner function
    int testInt = 0;
    auto addOne = [&] (){
        testInt++;
    };
    while(testInt < 10){
        addOne();
        cout << testInt << endl;
    }
    */
    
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
            fprintf(out_file, "EDGE %f %f %f %f\n", allTapWithEdge[i].startEdgeX.at(j), allTapWithEdge[i].startEdgeY.at(j), allTapWithEdge[i].endEdgeX.at(j), allTapWithEdge[i].endEdgeY.at(j));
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