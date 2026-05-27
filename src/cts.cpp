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
    vector<short int> listPID;
    short int tapId;
    int store; 
    int size;	
    short int maxX;
    short int maxY;
    short int minX;
    short int minY;
    int edgeSize;
};

struct allPin{
    vector<short int> x;
    vector<short int> y;
    vector<short int> pid;
};

struct allTap{
    vector<short int> x;
    vector<short int> y;
    vector<short int> tid;
};

struct groupOfNode{
    vector<short int> x;
    vector<short int> y;
    vector<int> cumulatedLength;
    int size;
};

struct groupOfEdge{
    vector<short int> leftNode;
    vector<short int> rightNode;
    vector<short int> distance;
    int size;
};

struct oneSetEdge{
    vector<short int> startEdgeX;
    vector<short int> startEdgeY;
    vector<short int> endEdgeX;
    vector<short int> endEdgeY;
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
/*
int findCapacity(int x, int y){
    int remainX = (int)x%10;
    //int remainY = (int)y%10;
    int ans = gridCapacity[y][x/10] / pow(10, remainX) % 10;
}
*/
/*
int addCapacity(){
    if(findCapacity == 0){
        int remainX = (int)x%10;
        gridCapacity[y][x/10] += pow(10, remainX);
    }
    
            if(gridCapacity[y][x/10] / pow(10, remainX) % 10 == 0){
                int remainX = (int)x%10;
                gridCapacity[y][x/10] += pow(10, remainX);
            }
}*/

int remainX(int x){
    return x % 10;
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
    //int remainX = 0;
    
    FILE * in_file = fopen(argv[2], "r");
    for(int i = 0;i < MAX_CLUSTER ;i++){
        //cluster[i].listPID = new vector<int>(0);
        cluster[i].tapId = 0;
        cluster[i].store = 0;
        cluster[i].size = 0;
        cluster[i].maxX = 0;
        cluster[i].maxY = 0;
        cluster[i].minX = 32000;
        cluster[i].minY = 32000;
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
    cout << "before grid extend" << endl;
    //grid for Capacity, init
    int gridSize = c_gridSize * 10;
    //char gridCapacity[gridSize][gridSize]; //742023
    
    unsigned int gridCapacity[gridSize][c_gridSize]; 
    /*
    for(int i = 0; i < c_capacity; i++){
        for(int j = 0; j < c_capacity; j++){
            for(int k = 0; k < 10; k++){
                gridCapacity[i][j] += (unsigned int)(1 * pow(10, k)) ;
            }
        }
    }*/
    for(int i = 0; i < gridSize; i++){
        for(int j = 0; j < c_gridSize; j++){
                gridCapacity[i][j] = 0;
        }
    }
    /*
    for(int i = 0; i < gridSize; i++){
        for(int j = 0; j < gridSize; j++){
            gridCapacity[i][j] = 0;
        }
    }
    */
    cout << "after grid extend" << endl;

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
            //gridCapacity[pinList.y.at(tempId)][pinList.x.at(tempId)] += 2;
            //cout << "remainX = " << remainX(pinList.x.at(tempId)) << endl;
            gridCapacity[pinList.y.at(tempId)][pinList.x.at(tempId)/10] += (int)pow(10, remainX(pinList.x.at(tempId)));
        }
        tempId = cluster[i].tapId;
        //cout << "Group Tap : " << tapList.tid.at(tempId) << " X: " << tapList.x.at(tempId) << " Y: " << tapList.y.at(tempId) << endl;
    }
    cout << "gridSize = " << gridSize << endl;
    cout << "c_gridSize = " << c_gridSize << endl;
    for(int i = 0; i < gridSize; i++){
        for(int j = 0; j < c_gridSize; j++){
            cout << gridCapacity[i][j] ;
        }
        cout << endl;
    }
    //exit(0);
    //cout << "\n\nTotal: " << pinNum << endl;
    //validation end
    Cluster tempCluster[MAX_CLUSTER];
    for(int i = 0; i < totalTap; i++){
        for(int j = 0; j < totalTap; j++){
            if(cluster[j].tapId == i){
                tempCluster[i] = cluster[j];
                break;
            }
        }
    }
    for(int i = 0; i < totalTap; i++){
        cluster[i] = tempCluster[i];
    }
    //-----------------------------------------start routing----------------------------------------------------------------
    cout << "------------start routing----------" << endl;
    GroupOfNode nullGroup;
    nullGroup.size = 0;
    OneSetEdge nullSetEdge;
    nullSetEdge.size = 0;
    int x1 = 0;
    int x2 = 0;
    int y1 = 0;
    int y2 = 0;
    int gridArea = gridSize * gridSize;
    cout << "------------forMaze boom----------" << endl;
    int max_maze = 1000*1000;
    int mazeSize = 0;
    int mazeArea = 0;
    if(gridArea <= max_maze){
        mazeArea = gridArea;
        mazeSize = gridSize;
    }else{
        if(gridSize <= 2000){
            mazeSize = 1000;
        }else if(gridSize <= 3000){
            mazeSize = 1000;
        }else if(gridSize <= 4000){
            mazeSize = 1000;
        }else{
            mazeSize = 1000;
        }
        mazeArea = mazeSize*mazeSize;
    } 
    cout << "maze area = " << mazeArea <<endl;
    unsigned char forMaze[mazeArea];
    cout << "------------before cluster----------" << endl;
    FILE * out_file = fopen(argv[4], "w");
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
        cout << "------------before this cluster ----------" << i << endl;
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
              //  printf("0: ef=%d, es=%d\n", e.first,e.second);
                int firstX = groupNode.x.at(e.first);
                int firstY = groupNode.y.at(e.first);
                int secondX = groupNode.x.at(e.second);
                int secondY = groupNode.y.at(e.second);
             //   printf("1: fx=%d, fy=%d, sx=%d, sy=%d\n", firstX,firstY,secondX,secondY);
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
                //int pOrM = 0; // 0=pattern, 1=maze
                
                //cout << "In pair 1.1: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepY != s_pt1Y){
                    if(stepY < s_pt1Y){
                        stepY++;
                        if(stepY >= s_pt1Y){
                            break;
                        }
                    }else{
                        stepY--;
                        if(stepY <= s_pt1Y){
                            break;
                        }
                    }
                    //s_pt1_Capacity += (int)gridCapacity[stepY][stepX]; //742023
                    
                    s_pt1_Capacity += (int)(gridCapacity[stepY][stepX/10]/(int)pow(10, remainX(stepX)) % 10);
                }
                //cout << "In pair 1.2: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepX != secondX){
                    if(stepX != s_pt1X){
                       // s_pt1_Capacity += (int)gridCapacity[stepY][stepX]; //742023
                       s_pt1_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
                    }
                    if(stepX < secondX){
                        stepX++;
                        if(stepX >= secondX){
                            break;
                        }
                    }else{
                        stepX--;
                        if(stepX <= secondX){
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
                            break;
                        }
                    }else{
                        stepX--;
                        if(stepX <= s_pt2X){
                            break;
                        }
                    }
                    //s_pt2_Capacity += (int)gridCapacity[stepY][stepX]; //742023
                    s_pt2_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
                }
                //cout << "In pair 1.4: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
                while(stepY != secondY){
                    if(stepY != s_pt2Y){
                        //s_pt2_Capacity += (int)gridCapacity[stepY][stepX]; //742023
                        s_pt2_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
                    }
                    if(stepY < secondY){
                        stepY++;
                        if(stepY >= secondY){
                            break;
                        }
                    }else{
                        stepY--;
                        if(stepY <= secondY){
                            break;
                        }
                    }
                }//s_pt2 capacity end

                //set steinerXY  **********2 steiner not valid, then do other route
                
              //  cout << "s1 capacity: "<<s_pt1_Capacity<<"  s2 capacity: "<<s_pt2_Capacity<<endl;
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
                    //steinerX = 0;
                    //steinerY = 0;
                    if(s_pt1_Capacity <= s_pt2_Capacity){
                        steinerX = s_pt1X;
                        steinerY = s_pt1Y;
                    }else{
                        steinerX = s_pt2X;
                        steinerY = s_pt2Y;
                    }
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
                int routeOK = 0;
                int mazeBoom = 0;
                
                while(routeOK == 0){
                    if(maze == 0){
                        //pattern routing
                        //1.1 cal new edge length
                        routeOK = 1;
                        newEdgeLength = 0;
                        if(mazeBoom == 1){
                            cout << "pattern success!"<<endl;
                        }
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
                        if(firstX == secondX || firstY == secondY){ //only horizontal/vertical
                            cx1 = firstX;
                            cy1 = firstY;
                            cx2 = secondX;
                            cy2 = secondY;
                            if(firstX == secondX){
                                if(firstY <= secondY){
                                    for(int j = firstY; j <= secondY; j++){
                                        //gridCapacity[j][firstX]++; //742023
                                        if(gridCapacity[j][firstX/10] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                            gridCapacity[j][firstX/10] += (int)pow(10, remainX(firstX));
                                        }
                                    }
                                }else{
                                    for(int j = firstY; j >= secondY; j--){
                                        //gridCapacity[j][firstX]++; //742023
                                        if(gridCapacity[j][firstX/10] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                            gridCapacity[j][firstX/10] += (int)pow(10, remainX(firstX));
                                        }
                                    }
                                }
                            }else{
                                if(firstX <= secondX){
                                    for(int j = firstX; j <= secondX; j++){
                                        //gridCapacity[firstY][j]++; //742023
                                        if(gridCapacity[firstY][j/10] / (int)pow(10, remainX(j)) % 10 == 0){
                                            gridCapacity[firstY][j/10] += (int)pow(10, remainX(j));
                                        }
                                    }
                                }else{
                                    for(int j = firstX; j >= secondX; j--){
                                        //gridCapacity[firstY][j]++;
                                        if(gridCapacity[firstY][j/10] / (int)pow(10, remainX(j)) % 10 == 0){
                                            gridCapacity[firstY][j/10] += (int)pow(10, remainX(j));
                                        }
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
                                        //gridCapacity[j][firstX]++; //742023
                                        if(gridCapacity[j][firstX/10] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                            gridCapacity[j][firstX/10] += (int)pow(10, remainX(firstX));
                                        }
                                    }
                                }else{
                                    for(int j = firstY; j >= steinerY; j--){
                                        //gridCapacity[j][firstX]++; //742023
                                        if(gridCapacity[j][firstX/10] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                            gridCapacity[j][firstX/10] += (int)pow(10, remainX(firstX));
                                        }
                                    }
                                }
                            }else{
                                if(firstX <= steinerX){
                                    for(int j = firstX; j <= steinerX; j++){
                                        //gridCapacity[firstY][j]++; //742023
                                        if(gridCapacity[firstY][j/10] / (int)pow(10, remainX(j)) % 10 == 0){
                                            gridCapacity[firstY][j/10] += (int)pow(10, remainX(j));
                                        }
                                    }
                                }else{
                                    for(int j = firstX; j >= steinerX; j--){
                                        //gridCapacity[firstY][j]++; //742023
                                        if(gridCapacity[firstY][j/10] / (int)pow(10, remainX(j)) % 10 == 0){
                                            gridCapacity[firstY][j/10] += (int)pow(10, remainX(j));
                                        }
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
                                        //gridCapacity[j][steinerX]++; //742023
                                        if(gridCapacity[j][steinerX/10] / (int)pow(10, remainX(steinerX)) % 10 == 0){
                                            gridCapacity[j][steinerX/10] += (int)pow(10, remainX(steinerX));
                                        }
                                    }
                                }else{
                                    for(int j = steinerY; j >= secondY; j--){
                                        //gridCapacity[j][steinerX]++; //742023
                                        if(gridCapacity[j][steinerX/10] / (int)pow(10, remainX(steinerX)) % 10 == 0){
                                            gridCapacity[j][steinerX/10] += (int)pow(10, remainX(steinerX));
                                        }
                                    }
                                }
                            }else{
                                if(steinerX <= secondX){
                                    for(int j = steinerX; j <= secondX; j++){
                                        //gridCapacity[steinerY][j]++; //742023
                                        if(gridCapacity[steinerY][j/10] / (int)pow(10, remainX(j)) % 10 == 0){
                                            gridCapacity[steinerY][j/10] += (int)pow(10, remainX(j));
                                        }
                                    }
                                }else{
                                    for(int j = steinerX; j >= secondX; j--){
                                        //gridCapacity[steinerY][j]++; //742023
                                        if(gridCapacity[steinerY][j/10] / (int)pow(10, remainX(j)) % 10 == 0){
                                            gridCapacity[steinerY][j/10] += (int)pow(10, remainX(j));
                                        }
                                    }
                                }
                            }
                            
                            
                            oneRoute.startEdgeX.push_back(cx1);
                            oneRoute.startEdgeY.push_back(cy1);
                            oneRoute.endEdgeX.push_back(cx2);
                            oneRoute.endEdgeY.push_back(cy2);
                            oneRoute.size++;
                            newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));
                            /*
                            if(firstX ==1660&&firstY ==240){
                                exit(0);
                            }
                            if(secondX ==1660&&secondY ==240){
                                exit(0);
                            }*/
                        }
                    }else{
                        //maze routing
                        //int gridArea = gridSize * gridSize;
                        //unsigned char forMaze[gridArea];
                      //  cout << "before forMaze1:" << endl;
                        int pOutBuffer[mazeArea/20];
                       // cout << "puffer boom" << endl;
                        //int *pOutBuffer = malloc(sizeof(int) * gridArea);
                        int to2DCount = 0;
                        int toMfirstX = (int)firstX;
                        int toMfirstY = (int)firstY;
                        int toMsecondX = (int)secondX;
                        int toMsecondY = (int)secondY;
                        int mazeOffsetLX = 0;
                        int mazeOffsetRX = 0;
                        int mazeOffsetBY = 0;
                        int mazeOffsetTY = 0;
                        int twoPointArea = 0;
                        //find twoPointArea
                        int xLength = 0;
                        int yLength = 0;
                        int completeMaze = 0; // 1=pair linked/no solution, 0=not completed
                        int mazeFirstX = -1;
                        int mazeFirstY = -1;
                        int mazeSecondX = -1;
                        int mazeSecondY = -1;
                        int minOffsetX = -1;
                        int maxOffsetX = -1;
                        int minOffsetY = -1;
                        int maxOffsetY = -1;
                        int wholeMazeRoute = 0;
                        while(completeMaze != 1){
                            if(mazeArea == gridArea){
                                //gridsize <= 100
                                completeMaze = 1;
                                mazeFirstX = toMfirstX;
                                mazeFirstY = toMfirstY;
                                mazeSecondX = toMsecondX;
                                mazeSecondY = toMsecondY;
                                minOffsetX = 0;
                                maxOffsetX = 0;
                                minOffsetY = 0;
                                maxOffsetY = 0;
                                mazeOffsetLX = 0;
                                mazeOffsetRX = gridSize - 1;
                                mazeOffsetBY = 0;
                                mazeOffsetTY = gridSize - 1;
                            }else{
                               // cout << "gridSize > 100" << endl;
                                //gridsize > 100
                                //need to find offset***
                                //exit(0);
                                if(mazeFirstX == -1){
                                    mazeFirstX = toMfirstX;
                                    mazeFirstY = toMfirstY;
                                    mazeSecondX = toMsecondX;
                                    mazeSecondY = toMsecondY;
                                }
                                xLength = (mazeFirstX - mazeSecondX);
                                if(xLength < 0){
                                    xLength *= -1;
                                }
                                xLength += 1;
                                
                              //  cout << "mazeFirstY = "<<mazeFirstY<<"   mazeSecondY = "<<mazeSecondY<<endl;
                                yLength = (mazeFirstY - mazeSecondY);
                                if(yLength < 0){
                                    yLength *= -1;
                                }
                                yLength += 1;
                                
                                twoPointArea = xLength * yLength;
                               // cout << "twoPointArea = "<<twoPointArea << endl;
                                if(twoPointArea <= mazeArea){
                                    //normal/last case (1 maze)
                                 //   cout << "twoPointArea <= mazeArea" << endl;
                                    completeMaze = 1;
                                    if(mazeSecondX != toMsecondX || mazeSecondY != toMsecondY){
                                        mazeFirstX = mazeSecondX;
                                        mazeFirstY = mazeSecondY;
                                        mazeSecondX = toMsecondX;
                                        mazeSecondY = toMsecondY;
                                    }
                                }else{
                                    //exceptional case (n mazes)
                                    //set immediate point
                                 //   cout << "twoPointArea > mazeArea, not complete maze" << endl;
                                    completeMaze = 0;
                                    if(mazeFirstX != toMfirstX || mazeFirstY != toMfirstY){
                                        mazeFirstX = mazeSecondX;
                                        mazeFirstY = mazeSecondY;
                                    }
                                    //find new point xy
                                    int lackX = (mazeFirstX - toMsecondX) + 1;
                                    int lackY = (mazeFirstY - toMsecondY) + 1;
                                    if(lackX > mazeSize){
                                        mazeSecondX = mazeFirstX - (mazeSize - 1);
                                        mazeSecondY = mazeFirstY;
                                        xLength = mazeSize;
                                    }else if(lackX < -mazeSize){
                                        mazeSecondX = mazeFirstX + (mazeSize - 1);
                                        mazeSecondY = mazeFirstY;
                                        xLength = mazeSize;
                                    }
                                    if(lackY > mazeSize){
                                        mazeSecondY = mazeFirstY - (mazeSize - 1);
                                        mazeSecondX = mazeFirstX;
                                        yLength = mazeSize;
                                    }else if(lackY < -mazeSize){
                                        mazeSecondY = mazeFirstY + (mazeSize - 1);
                                        mazeSecondX = mazeFirstX;
                                        yLength = mazeSize;
                                    }
                                }
                                //offset for mazeXY
                             //   cout <<"xLength = "<< xLength << endl;
                            //    cout <<"yLength = "<< yLength << endl;
                                int lackOffsetX = mazeSize - xLength;
                                int lackOffsetY = mazeSize - yLength;
                                if(lackOffsetX < 0){
                                    lackOffsetY += lackOffsetX*-1;
                                    lackOffsetX = 0;
                                }
                                if(lackOffsetY < 0){
                                    lackOffsetX += lackOffsetY*-1;
                                    lackOffsetY = 0;
                                }
                              //  cout <<"mazeSize = "<< mazeSize << endl;
                              //  cout <<"lackOffsetX = "<< lackOffsetX << endl;
                              //  cout <<"lackOffsetY = "<< lackOffsetY << endl;
                              //  cout <<"mazeFirstX = "<< mazeFirstX << endl;
                             //   cout <<"mazeSecondX = "<< mazeSecondX << endl;
                                minOffsetX = (mazeFirstX >= mazeSecondX) ? mazeSecondX : mazeFirstX;
                                maxOffsetX = (mazeFirstX >= mazeSecondX) ? mazeFirstX : mazeSecondX;
                               // cout <<"mazeFirstY = "<< mazeFirstY << endl;
                              //  cout <<"mazeSecondY = "<< mazeSecondY << endl;
                              //  cout <<"minOffsetX = "<< minOffsetX << endl;
                              //  cout <<"maxOffsetX = "<< maxOffsetX << endl;
                                minOffsetY = (mazeFirstY >= mazeSecondY) ? mazeSecondY : mazeFirstY;
                                maxOffsetY = (mazeFirstY >= mazeSecondY) ? mazeFirstY : mazeSecondY;
                              //  cout <<"minOffsetY = "<< minOffsetY << endl;
                                //cout <<"maxOffsetY = "<< maxOffsetY << endl;
                                //find Offset
                              //  cout <<"gridSize = "<< gridSize << endl;
                               // cout <<"maxOffsetX + ceil(lackOffsetX/2) = "<< maxOffsetX + ceil((double)lackOffsetX/2) << endl;
                                if(minOffsetX - ceil((double)lackOffsetX/2) < 0){
                                 //   cout << "x1" << endl;
                                    mazeOffsetLX = 0;
                                    mazeOffsetRX = maxOffsetX + (lackOffsetX - minOffsetX);
                                }else if(maxOffsetX + ceil((double)lackOffsetX/2) > gridSize - 1){
                                //    cout << "x2" << endl;
                                    mazeOffsetRX = gridSize - 1;
                                    mazeOffsetLX = minOffsetX - (lackOffsetX - ((gridSize - 1) - maxOffsetX));
                                }else{
                                //    cout << "x3" << endl;
                                    mazeOffsetLX = minOffsetX - floor((double)lackOffsetX/2);
                                    mazeOffsetRX = maxOffsetX + ceil((double)lackOffsetX/2);
                                }
                                if(minOffsetY - ceil((double)lackOffsetY/2) < 0){
                                //    cout << "y1" << endl;
                                    mazeOffsetBY = 0;
                                    mazeOffsetTY = maxOffsetY + (lackOffsetY - minOffsetY);
                                }else if(maxOffsetY + ceil((double)lackOffsetY/2) > gridSize - 1){
                                 //   cout << "y2" << endl;
                                    mazeOffsetTY = gridSize - 1;
                                    mazeOffsetBY = minOffsetY - (lackOffsetY - ((gridSize - 1) - maxOffsetY));
                                }else{
                                  //  cout << "y3" << endl;
                                  //  cout << "ceil(lackOffsetY/2) = " << ceil((double)lackOffsetY/2) <<endl;
                                 //   cout << "floor(lackOffsetY/2) = " << floor((double)lackOffsetY/2) <<endl;
                                 //   cout <<"minOffsetY = "<< minOffsetY << endl;
                                //    cout <<"maxOffsetY = "<< maxOffsetY << endl;
                                    mazeOffsetBY = minOffsetY - floor((double)lackOffsetY/2);
                                    mazeOffsetTY = maxOffsetY + ceil((double)lackOffsetY/2);
                                }
                            }
                           // cout <<"mazeOffsetBY = "<< mazeOffsetBY << endl;
                           // cout <<"mazeOffsetTY = "<< mazeOffsetTY << endl;
                          //  cout <<"mazeOffsetLX = "<< mazeOffsetLX << endl;
                           // cout <<"mazeOffsetRX = "<< mazeOffsetRX << endl;
                           // cout << "before forMaze2:" << endl;
                            //cout <<"minOffsetY = "<< minOffsetY << endl;
                           // cout <<"minOffsetY + mazeOffsetBY = "<< minOffsetY + mazeOffsetBY<<"   maxOffsetY + mazeOffsetTY = "<<maxOffsetY + mazeOffsetTY<< endl;
                            //cout <<"minOffsetX + mazeOffsetLX = "<< minOffsetX + mazeOffsetLX<<"   maxOffsetX + mazeOffsetRX = "<<maxOffsetX + mazeOffsetRX<< endl;
                            //cout <<"mazeArea = " << mazeArea << endl;
                            for(int j = mazeOffsetBY; j <= mazeOffsetTY; j++){
                                for(int k = mazeOffsetLX; k <= mazeOffsetRX; k++){
                                    //cout << "";
                                    //cout << "j = "<<j<<"  k = "<< k<<endl;
                                    //if(gridCapacity[j][k] == 0){
                                    if(gridCapacity[j][k/10] / (int)pow(10, remainX(k)) % 10 == 0){
                                        forMaze[to2DCount] = 1; 
                                    }else{
                                        forMaze[to2DCount] = 0;
                                    }
                                    if(j==mazeFirstY&&k==mazeFirstX){
                                        forMaze[to2DCount] = 1;
                                    }
                                    if(j==mazeSecondY&&k==mazeSecondX){
                                        forMaze[to2DCount] = 1;
                                    }
                                    to2DCount++;
                                // cout << "forMaze count = " << to2DCount << endl;
                                }
                            }
                           // cout << "formaze boom";
                         //   printf("\n");
                            to2DCount = 0;
                            for(int j = mazeOffsetBY; j <= mazeOffsetTY; j++){
                                for(int k = mazeOffsetLX; k <= mazeOffsetRX; k++){
                                // printf("%d ", forMaze[to2DCount]);
                                    to2DCount++;
                                }
                            // printf("\n");
                            }
                            int mazeYLength = (mazeOffsetTY - mazeOffsetBY) + 1;
                            int mazeXLength = (mazeOffsetRX - mazeOffsetLX) + 1;
                            int mazeNewArea = mazeYLength * mazeXLength;
                            //

                            
                          //  printf("2:a fx=%d, fy=%d, sx=%d, sy=%d, mazeXLength=%d, mazeYLength=%d, mazeNewArea = %d\n", mazeFirstX - mazeOffsetLX,mazeFirstY- mazeOffsetBY,mazeSecondX - mazeOffsetLX, mazeSecondY- mazeOffsetBY, mazeXLength, mazeYLength, mazeNewArea);
                            int mazeSuccess = AStarFindPath(mazeFirstX - mazeOffsetLX, mazeFirstY - mazeOffsetBY, mazeSecondX - mazeOffsetLX, mazeSecondY - mazeOffsetBY, forMaze, mazeXLength, mazeYLength, pOutBuffer , mazeNewArea/4);
                            if(mazeSuccess == -1){
                                printf("no path from (%d, %d) to (%d, %d)", toMfirstX, toMfirstY, toMsecondX, toMsecondY);
                                //cout<<"wholeMazeRoute = "<< wholeMazeRoute<< endl;
                               // cout<<"completeMaze = "<< completeMaze<< endl;
                                for(int k = 0; k < wholeMazeRoute; k++){
                                    cout << "pop_back" << k << endl;
                                    oneRoute.startEdgeX.pop_back();
                                    oneRoute.startEdgeY.pop_back();
                                    oneRoute.endEdgeX.pop_back();
                                    oneRoute.endEdgeY.pop_back();
                                    oneRoute.size--;
                                    newEdgeLength -= newEdgeLengthList.back();
                                    newEdgeLengthList.pop_back();
                                }
                                //todo: overlap/game over
                                maze = 0;
                                mazeBoom = 1;
                                completeMaze = 1;
                            }else{
                                if(completeMaze == 1){
                                    routeOK = 1;
                                }
                               // printf("Maze success from (%d, %d) to (%d, %d)\n", mazeFirstX, mazeFirstY, mazeSecondX, mazeSecondY);
                                newEdgeLength += 1; //492023
                                for(int j = 0; j < mazeSuccess - 1; j++){
                                    int mFirstX = pOutBuffer[j] % mazeXLength + mazeOffsetLX;
                                    int mFirstY = pOutBuffer[j] / mazeYLength + mazeOffsetBY;
                                    int mSecondX = pOutBuffer[j+1] % mazeXLength + mazeOffsetLX;
                                    int mSecondY = pOutBuffer[j+1] / mazeYLength + mazeOffsetBY;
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
                                       // cout << "mazeOffsetLX = "<<mazeOffsetLX<<"  mazeOffsetBY = "<<mazeOffsetBY<<endl;
                                        mFirstX = mazeFirstX;
                                        mFirstY = mazeFirstY;
                                        mSecondX = (pOutBuffer[j+1] % mazeXLength) + mazeOffsetLX;
                                        mSecondY = (pOutBuffer[j+1] / mazeYLength) + mazeOffsetBY;
                                        //gridCapacity[mFirstY][mFirstX]++;
                                        if(gridCapacity[mFirstY][mFirstX/10] / (int)pow(10, remainX(mFirstX)) % 10 == 0){
                                            gridCapacity[mFirstY][mFirstX/10] += (int)pow(10, remainX(mFirstX));
                                        }
                                        if(mFirstX == mSecondX){
                                            vOrH = 0;
                                        }else{
                                            vOrH = 1;
                                        }
                                        msX = mFirstX;
                                        msY = mFirstY;
                                        meX = mSecondX;
                                        meY = mSecondY;
                                        //printf("start forming edge: msx:%d msy:%d mex:%d mey:%d\n",msX,msY,meX,meY);
                                    }else{
                                        mFirstX = (pOutBuffer[j] % mazeXLength) + mazeOffsetLX;
                                        mFirstY = (pOutBuffer[j] / mazeYLength) + mazeOffsetBY;
                                        mSecondX = (pOutBuffer[j+1] % mazeXLength) + mazeOffsetLX;
                                        mSecondY = (pOutBuffer[j+1] / mazeYLength) + mazeOffsetBY;
                                    }
                                    //gridCapacity[mSecondY][mSecondX]++;
                                    if(gridCapacity[mSecondY][mSecondX/10] / (int)pow(10, remainX(mSecondX)) % 10 == 0){
                                        gridCapacity[mSecondY][mSecondX/10] += (int)pow(10, remainX(mSecondX));
                                    }
                                    
                                    if(vOrH == 0){
                                        if(mFirstX != mSecondX){
                                            //vertical end edge and to horizontal
                                            oneRoute.startEdgeX.push_back(msX);
                                            oneRoute.startEdgeY.push_back(msY);
                                            oneRoute.endEdgeX.push_back(meX);
                                            oneRoute.endEdgeY.push_back(meY);
                                            oneRoute.size++;
                                            newEdgeLengthList.push_back(manhattan_distance(msX, meX, msY, meY));
                                            wholeMazeRoute++;
                                            if(msX != meX && msY != meY){
                                                cout << "error 1a"<<endl;
                                                exit(0);
                                            }
                                           // cout << "vertical" << endl;
                                           // printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,meX,meY);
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
                                            wholeMazeRoute++;
                                            if(msX != meX && msY != meY){
                                                cout << "error 2a"<<endl;
                                                exit(0);
                                            }
                                           // cout << "horizontal" << endl;
                                            //printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,meX,meY);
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
                                        wholeMazeRoute++;
                                        if(msX != meX && msY != meY){
                                                cout << "error 3a"<<endl;
                                                exit(0);
                                            }
                                       // cout << "j = mazeS - 2" << endl;
                                        //printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,mSecondX,mSecondY);
                                        break;
                                    }
                                }  
                            }
                        }
                    }
                }
                
                
                if(smallPlusNew >= largerCumulated){
                    //no snacking
                   // cout << "no snacking" << endl;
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
                    //snacking
                    //new snacking
                    //demo.insert(demo.begin(), 3);
                   // cout << "need snacking" << endl;
                    int sMinX = gridSize + 1;
                    int sMaxX = -1;
                    int sMinY = gridSize + 1;
                    int sMaxY = -1;
                    //route square
                   // cout << "route square" << endl;
                    for(int j = 0; j < (int)oneRoute.size; j++){
                        sMaxX = (oneRoute.startEdgeX.at(j) >= sMaxX) ? oneRoute.startEdgeX.at(j) : sMaxX;
                        sMaxX = (oneRoute.endEdgeX.at(j) >= sMaxX) ? oneRoute.endEdgeX.at(j) : sMaxX;
                        sMinX = (oneRoute.startEdgeX.at(j) <= sMinX) ? oneRoute.startEdgeX.at(j) : sMinX;
                        sMinX = (oneRoute.endEdgeX.at(j) <= sMinX) ? oneRoute.endEdgeX.at(j) : sMinX;
                        sMaxY = (oneRoute.startEdgeY.at(j) >= sMaxY) ? oneRoute.startEdgeY.at(j) : sMaxY;
                        sMaxY = (oneRoute.endEdgeY.at(j) >= sMaxY) ? oneRoute.endEdgeY.at(j) : sMaxY;
                        sMinY = (oneRoute.startEdgeY.at(j) <= sMinY) ? oneRoute.startEdgeY.at(j) : sMinY;
                        sMinY = (oneRoute.endEdgeY.at(j) <= sMinY) ? oneRoute.endEdgeY.at(j) : sMinY;
                    }
                    int needSnackLength = largerCumulated - smallPlusNew;
                    //int addedEdges = 0;
                    int snackSuccess = 1;
                    while(needSnackLength > 0){
                      //  cout << "needSnackLength > 0 = " << needSnackLength << endl;
                        int noSolution = 1;
                        int routeIndex = 0;
                        int allEdge = (int)oneRoute.size;
                        for(int j = 0; j < allEdge; j++){
                            //from first edge, find snack space
                          //  cout << "allEdge: "<< allEdge << endl;
                            //cout << "j: "<< j << endl;
                            int weLength = newEdgeLengthList.at(routeIndex);
                          //  cout << "weLength: "<< weLength << endl;
                            int addOneSameEdge = 0;
                            for(int k = 0; k < weLength; k++){
                              //  cout << "k: "<< k << endl;
                                int wsX = 0;
                                int wsY = 0;
                                int weX = 0;
                                int weY = 0;
                                int oX = 0;
                                int oY = 0;
                                //int newPos = j + addedEdges;
                                int newPos = routeIndex;
                                int leftOK = 0;
                                int rightOK = 0;
                                int bottomOK = 0;
                                int topOK = 0;
                                int sx1 = -1;
                                int sy1 = -1;
                                int sx2 = -1;
                                int sy2 = -1;
                                int sx3 = -1;
                                int sy3 = -1;
                                int sx4 = -1;
                                int sy4 = -1;
                                //int insertLast = 0;
                               // cout << "newPos = " << newPos << endl;
                               // cout << "oneRoute size = " << oneRoute.startEdgeX.size() << endl;
                                //cout << "oneRoute size = " << oneRoute.endEdgeX.size() << endl;
                                if(oneRoute.startEdgeX.at(newPos) == oneRoute.endEdgeX.at(newPos)){
                                //    cout << "vertical: " << endl;
                                    //vertical
                                    wsX = oneRoute.startEdgeX.at(newPos); //1
                                    weX = wsX; //1
                                    oX = oneRoute.startEdgeX.at(newPos);
                                    oY = oneRoute.startEdgeY.at(newPos);
                                    if(oneRoute.startEdgeY.at(newPos) < oneRoute.endEdgeY.at(newPos)){ //1
                                        //upwards  
                                        wsY = oneRoute.startEdgeY.at(newPos) + addOneSameEdge; //0.5
                                        weY = wsY + 1; //1
                                    }else{
                                        //downwards
                                        wsY = oneRoute.startEdgeY.at(newPos) - addOneSameEdge; //0.5
                                        weY = wsY - 1; //1
                                    }
                                    //lOrR
                                    //check left
                                    if(wsX > 0){ //1
                                        //if(gridCapacity[wsY][wsX-1] == 0 && gridCapacity[weY][weX-1] == 0){
                                        if(gridCapacity[wsY][(wsX-1)/10] / (int)pow(10, remainX(wsX-1)) % 10 == 0 && gridCapacity[weY][(weX-1)/10] / (int)pow(10, remainX(weX-1)) % 10 == 0){
                                            leftOK = 1;
                                        }
                                    }
                                    //check right
                                    if(wsX < gridSize-1){ //1
                                        //if(gridCapacity[wsY][wsX+1] == 0 && gridCapacity[weY][weX+1] == 0){
                                        if(gridCapacity[wsY][(wsX+1)/10] / (int)pow(10, remainX(wsX+1)) % 10 == 0 && gridCapacity[weY][(weX+1)/10] / (int)pow(10, remainX(weX+1)) % 10 == 0){
                                            rightOK = 1;
                                        }
                                    }
                                    //both ok
                                    if(leftOK == 1 && rightOK == 1){
                                        if(sMinX == sMaxX){
                                            if(wsX >= (gridSize - wsX)){
                                                rightOK = 0;
                                            }else{
                                                leftOK = 0;
                                            }
                                        }else{
                                            if((wsX - sMinX)>=(sMaxX - wsX)){
                                                rightOK = 0;
                                            }else{
                                                leftOK = 0;
                                            }
                                        }
                                    }
                                    if(leftOK == 1 || rightOK == 1){
                                        sx1 = weX;
                                        sy1 = weY;
                                        sx4 = wsX;
                                        sy4 = wsY;

                                        sy3 = sy4;
                                        sy2 = sy1;
                                        if(leftOK == 1){
                                            //goLeft
                                            sx2 = sx1 - 1;
                                        }else if(rightOK == 1){
                                            //goRight
                                            sx2 = sx1 + 1;
                                        }
                                        sx3 = sx2;
                                        /*
                                        if(oneRoute.startEdgeY.at(newPos) < oneRoute.endEdgeY.at(newPos)){
                                            //upwards reverse
                                            sy3 = sy2--;
                                        }else{
                                            //downwards reverse
                                            sy3 = sy2++;
                                        }*/
                                        if(newEdgeLengthList.at(newPos) <= 1){
                                            //erase edge with 1 unit
                                            
                                            oneRoute.startEdgeX.erase(oneRoute.startEdgeX.begin() + newPos);
                                            oneRoute.startEdgeY.erase(oneRoute.startEdgeY.begin() + newPos);
                                            oneRoute.endEdgeX.erase(oneRoute.endEdgeX.begin() + newPos);
                                            oneRoute.endEdgeY.erase(oneRoute.endEdgeY.begin() + newPos);
                                            oneRoute.size--;
                                            newEdgeLengthList.erase(newEdgeLengthList.begin() + newPos);
                                            routeIndex--;
                                            
                                            //newPos--;
                                        }else{
                                            if(oneRoute.startEdgeY.at(newPos) < oneRoute.endEdgeY.at(newPos)){
                                                //shrink edge by 1 upwards
                                                oneRoute.startEdgeY.at(newPos) = oneRoute.startEdgeY.at(newPos) + 1 + addOneSameEdge;
                                            }else{
                                                //shrink edge by 1 downwards
                                                oneRoute.startEdgeY.at(newPos) = oneRoute.startEdgeY.at(newPos) - 1 - addOneSameEdge;
                                            }
                                            newEdgeLengthList.at(newPos) = newEdgeLengthList.at(newPos) - (1 + addOneSameEdge);
                                        }
                                        newEdgeLength -= 1 + addOneSameEdge;
                                    }else{
                                        //cannot snack this way
                                        //addOneSameEdge++;
                                    }
                                }else{
                                    //horizontal
                                 //   cout << "horizontal: " << endl;
                                    //cout << "At oneRoute newPos : sx :" << oneRoute.startEdgeX.at(newPos) << "  sy :" << oneRoute.startEdgeY.at(newPos) << "  ex :" << oneRoute.endEdgeX.at(newPos) << "  ey :" << oneRoute.endEdgeY.at(newPos) << endl;
                                    wsY = oneRoute.startEdgeY.at(newPos);
                                    weY = wsY;
                                    oX = oneRoute.startEdgeX.at(newPos);
                                    oY = oneRoute.startEdgeY.at(newPos);
                                    if(oneRoute.startEdgeX.at(newPos) < oneRoute.endEdgeX.at(newPos)){
                                        //rightwards
                                        wsX = oneRoute.startEdgeX.at(newPos) + addOneSameEdge;
                                        weX = wsX + 1;
                                    }else{
                                        //leftwards
                                        wsX = oneRoute.startEdgeX.at(newPos) - addOneSameEdge;
                                        weX = wsX - 1;
                                    }
                                    //cout << "wsx :" << wsX << "  wsy :" << wsY << "  wex :" << weX << "  wey :" << weY << endl;
                                   // cout << "cap s: " << endl;
                                    //uOrD
                                    //check bottom
                                    if(wsY > 0){
                                        //if(gridCapacity[wsY-1][wsX] == 0 && gridCapacity[weY-1][weX] == 0){
                                        if(gridCapacity[wsY-1][(wsX)/10] / (int)pow(10, remainX(wsX)) % 10 == 0 && gridCapacity[weY-1][(weX)/10] / (int)pow(10, remainX(weX)) % 10 == 0){
                                            bottomOK = 1;
                                        }
                                    }
                                    //cout << "cap e: " << endl;
                                    //check top
                                   // cout << "cap s2: " << endl;
                                    if(wsY < gridSize-1){
                                        //if(gridCapacity[wsY+1][wsX] == 0 && gridCapacity[weY+1][weX] == 0){
                                        if(gridCapacity[wsY+1][(wsX)/10] / (int)pow(10, remainX(wsX)) % 10 == 0 && gridCapacity[weY+1][(weX)/10] / (int)pow(10, remainX(weX)) % 10 == 0){
                                            topOK = 1;
                                        }
                                    }
                                  //  cout << "cap e2: " << endl;
                                    //both ok
                                    if(topOK == 1 && bottomOK == 1){
                                        if(sMinY == sMaxY){
                                            if(wsY >= (gridSize - wsY)){
                                                topOK = 0;
                                            }else{
                                                bottomOK = 0;
                                            }
                                        }else{
                                            if((wsY - sMinY)>=(sMaxY - wsY)){
                                                topOK = 0;
                                            }else{
                                                bottomOK = 0;
                                            }
                                        }
                                    }
                                    if(bottomOK == 1 || topOK == 1){
                                        sx1 = weX;
                                        sy1 = weY;
                                        sx4 = wsX;
                                        sy4 = wsY;
                                        //cout << "sx4 :" << sx4 << "  sy4 :" << sy4 << "  sx1 :" << sx1 << "  sy1 :" << sy1 << endl;
                                        sx3 = sx4;
                                        sx2 = sx1;
                                        if(bottomOK == 1){
                                            //goBottom
                                           // cout << "bottom" << endl;
                                            sy2 = sy1 - 1;
                                        }else if(topOK == 1){
                                            //goTop
                                           // cout << "top" << endl;
                                            sy2 = sy1 + 1;
                                        }
                                        sy3 = sy2;
                                        /*
                                        if(oneRoute.startEdgeX.at(newPos) < oneRoute.endEdgeX.at(newPos)){
                                            //rightwards reverse
                                            sx3 = sx2--;
                                        }else{
                                            //leftwards reverse
                                            sx3 = sx2++;
                                        }*/
                                      //  cout << "sx3 :" << sx3 << "  sy3 :" << sy3 << "  sx2 :" << sx2 << "  sy2 :" << sy2 << endl;
                                        if(newEdgeLengthList.at(newPos) <= 1){
                                            //erase edge with 1 unit
                                            
                                            oneRoute.startEdgeX.erase(oneRoute.startEdgeX.begin() + newPos);
                                            oneRoute.startEdgeY.erase(oneRoute.startEdgeY.begin() + newPos);
                                            oneRoute.endEdgeX.erase(oneRoute.endEdgeX.begin() + newPos);
                                            oneRoute.endEdgeY.erase(oneRoute.endEdgeY.begin() + newPos);
                                            oneRoute.size--;
                                            newEdgeLengthList.erase(newEdgeLengthList.begin() + newPos);
                                            routeIndex--;
                                            
                                            //newPos--;
                                        }else{
                                            if(oneRoute.startEdgeX.at(newPos) < oneRoute.endEdgeX.at(newPos)){
                                                //shrink edge by 1 rightwards
                                                oneRoute.startEdgeX.at(newPos) = oneRoute.startEdgeX.at(newPos) + 1 + addOneSameEdge;
                                            }else{
                                                //shrink edge by 1 leftwards
                                                oneRoute.startEdgeX.at(newPos) = oneRoute.startEdgeX.at(newPos) - 1 - addOneSameEdge;
                                            }
                                            newEdgeLengthList.at(newPos)= newEdgeLengthList.at(newPos) - (1 + addOneSameEdge);
                                        }
                                        newEdgeLength -= 1 + addOneSameEdge;
                                    }else{
                                        //cannot snack this way
                                        //addOneSameEdge++;
                                    }
                                }
                                //cout << "before OK" << endl;
                                if(leftOK == 1 || rightOK == 1 || bottomOK == 1 || topOK == 1){
                                    
                                  //  cout << "oneset: " << endl;
                                  //  cout << sx2 << " " << sy2 << "     " << sx1 << " " << sy1 << endl;
                                  //  cout << sx3 << " " << sy3 << "     " << sx2 << " " << sy2 << endl;
                                 //   cout << sx4 << " " << sy4 << "     " << sx3 << " " << sy3 << endl;
                                   // cout << "size before insert: " << oneRoute.startEdgeX.size() << endl;
                                   // cout << "edge index before insert: " << routeIndex << endl;
                                    //first new edge
                                    /*
                                    if(newPos == oneRoute.startEdgeX.size()){
                                        oneRoute.startEdgeX.push_back(sx2);
                                        oneRoute.startEdgeY.push_back(sy2);
                                        oneRoute.endEdgeX.push_back(sx1);
                                        oneRoute.endEdgeY.push_back(sy1);
                                        gridCapacity[sy2][sx2]++;
                                        oneRoute.size++;
                                        newEdgeLength++;
                                        newEdgeLengthList.push_back(1);
                                        routeIndex++;
                                        //second new edge
                                        oneRoute.startEdgeX.push_back(sx3);
                                        oneRoute.startEdgeY.push_back(sy3);
                                        oneRoute.endEdgeX.push_back(sx2);
                                        oneRoute.endEdgeY.push_back(sy2);
                                        gridCapacity[sy3][sx3]++;
                                        oneRoute.size++;
                                        newEdgeLength++;
                                        newEdgeLengthList.push_back(1);
                                        routeIndex++;
                                        //third new edge
                                        oneRoute.startEdgeX.push_back(sx4);
                                        oneRoute.startEdgeY.push_back(sy4);
                                        oneRoute.endEdgeX.push_back(sx3);
                                        oneRoute.endEdgeY.push_back(sy3);
                                        oneRoute.size++;
                                        newEdgeLength++;
                                        newEdgeLengthList.push_back(1);
                                        routeIndex++;
                                    }else{
                                        */
                                        
                                        oneRoute.startEdgeX.insert(oneRoute.startEdgeX.begin() + newPos, sx2);
                                        oneRoute.startEdgeY.insert(oneRoute.startEdgeY.begin() + newPos, sy2);
                                        oneRoute.endEdgeX.insert(oneRoute.endEdgeX.begin() + newPos, sx1);
                                        oneRoute.endEdgeY.insert(oneRoute.endEdgeY.begin() + newPos, sy1);
                                        //gridCapacity[sy2][sx2]++;
                                        if(gridCapacity[sy2][sx2/10] / (int)pow(10, remainX(sx2)) % 10 == 0){
                                            gridCapacity[sy2][sx2/10] += (int)pow(10, remainX(sx2));
                                        }
                                        oneRoute.size++;
                                        newEdgeLength++;
                                        newEdgeLengthList.insert(newEdgeLengthList.begin() + newPos, 1);
                                        routeIndex++;
                                        //second new edge
                                        oneRoute.startEdgeX.insert(oneRoute.startEdgeX.begin() + newPos, sx3);
                                        oneRoute.startEdgeY.insert(oneRoute.startEdgeY.begin() + newPos, sy3);
                                        oneRoute.endEdgeX.insert(oneRoute.endEdgeX.begin() + newPos, sx2);
                                        oneRoute.endEdgeY.insert(oneRoute.endEdgeY.begin() + newPos, sy2);
                                        //gridCapacity[sy3][sx3]++;
                                        if(gridCapacity[sy3][sx3/10] / (int)pow(10, remainX(sx3)) % 10 == 0){
                                            gridCapacity[sy3][sx3/10] += (int)pow(10, remainX(sx3));
                                        }
                                        oneRoute.size++;
                                        newEdgeLength++;
                                        newEdgeLengthList.insert(newEdgeLengthList.begin() + newPos, 1);
                                        routeIndex++;
                                        //third new edge
                                        oneRoute.startEdgeX.insert(oneRoute.startEdgeX.begin() + newPos, sx4);
                                        oneRoute.startEdgeY.insert(oneRoute.startEdgeY.begin() + newPos, sy4);
                                        oneRoute.endEdgeX.insert(oneRoute.endEdgeX.begin() + newPos, sx3);
                                        oneRoute.endEdgeY.insert(oneRoute.endEdgeY.begin() + newPos, sy3);
                                        oneRoute.size++;
                                        newEdgeLength++;
                                        newEdgeLengthList.insert(newEdgeLengthList.begin() + newPos, 1);
                                        routeIndex++;
                                        if(addOneSameEdge != 0){
                                        //    cout << "link again"<<endl;
                                            //link again end=sxy4, start = oXY
                                            oneRoute.startEdgeX.insert(oneRoute.startEdgeX.begin() + newPos, oX);
                                            oneRoute.startEdgeY.insert(oneRoute.startEdgeY.begin() + newPos, oY);
                                            oneRoute.endEdgeX.insert(oneRoute.endEdgeX.begin() + newPos, sx4);
                                            oneRoute.endEdgeY.insert(oneRoute.endEdgeY.begin() + newPos, sy4);
                                            oneRoute.size++;
                                            newEdgeLength += manhattan_distance(oX,sx4,oY,sy4);
                                            newEdgeLengthList.insert(newEdgeLengthList.begin() + newPos, manhattan_distance(oX,sx4,oY,sy4));
                                            routeIndex++;
                                        }
                                        
                                    //}
                                    //added edge modify
                                    sMaxX = (sx2 >= sMaxX) ? sx2 : sMaxX;
                                    sMaxX = (sx3 >= sMaxX) ? sx3 : sMaxX;
                                    sMinX = (sx2 <= sMinX) ? sx2 : sMinX;
                                    sMinX = (sx3 <= sMinX) ? sx3 : sMinX;
                                    sMaxY = (sy2 >= sMaxY) ? sy2 : sMaxY;
                                    sMaxY = (sy3 >= sMaxY) ? sy3 : sMaxY;
                                    sMinY = (sy2 <= sMinY) ? sy2 : sMinY;
                                    sMinY = (sy3 <= sMinY) ? sy3 : sMinY;
                                    needSnackLength -= 2;
                                    //addedEdges += 2;
                                    noSolution = 0;
                                    addOneSameEdge = 0;
                                   // cout << "size after insert: " << oneRoute.startEdgeX.size() << endl;
                                   // cout << "edge index after insert: " << routeIndex << endl;
                                }else{
                                    //routeIndex++;
                                    addOneSameEdge++;
                                }
                               // cout << "addOneSameEdge = "<< addOneSameEdge << endl;
                            }
                            routeIndex++;
                        }
                       // cout << "out find space" << endl;
                        if(noSolution == 1){
                            //do not zero skew
                            snackSuccess = 0;
                            break;
                        }
                    }

                    for(int z = 0; z < oneRoute.size; z++){
                       // cout << "before combine : sx :" << oneRoute.startEdgeX.at(z) << "  sy :" << oneRoute.startEdgeY.at(z) << "  ex :" << oneRoute.endEdgeX.at(z) << "  ey :" << oneRoute.endEdgeY.at(z) << endl;
                    }
                    //combine route
                    OneSetEdge combineOneRoute;
                    combineOneRoute = nullSetEdge;
                    vector<int> combineEdgeLengthList;
                    int vCount = 0;
                    int hCount = 0;
                    int cFirstX = -1;
                    int cFirstY = 0;
                    int cSecondX = 0;
                    int cSecondY = 0;
                    //int nextVH = 0;

                    for(int j = 0; j < oneRoute.size; j++){
                        if(j != oneRoute.size - 1){
                            if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                //now vertical
                                if(hCount != 0){
                                    cSecondX = oneRoute.endEdgeX.at(j-1);
                                    cSecondY = oneRoute.endEdgeY.at(j-1);
                                    combineOneRoute.startEdgeX.push_back(cFirstX);
                                    combineOneRoute.startEdgeY.push_back(cFirstY);
                                    combineOneRoute.endEdgeX.push_back(cSecondX);
                                    combineOneRoute.endEdgeY.push_back(cSecondY);
                                    combineOneRoute.size++;
                                    combineEdgeLengthList.push_back(manhattan_distance(cFirstX, cSecondX, cFirstY, cSecondY));
                                    hCount = 0;
                                }
                                vCount++;
                                if(vCount == 1 && hCount == 0){
                                    //set firstXY
                                    cFirstX = oneRoute.startEdgeX.at(j);
                                    cFirstY = oneRoute.startEdgeY.at(j);
                                }
                            }else{
                                if(vCount != 0){
                                    cSecondX = oneRoute.endEdgeX.at(j-1);
                                    cSecondY = oneRoute.endEdgeY.at(j-1);
                                    combineOneRoute.startEdgeX.push_back(cFirstX);
                                    combineOneRoute.startEdgeY.push_back(cFirstY);
                                    combineOneRoute.endEdgeX.push_back(cSecondX);
                                    combineOneRoute.endEdgeY.push_back(cSecondY);
                                    combineOneRoute.size++;
                                    combineEdgeLengthList.push_back(manhattan_distance(cFirstX, cSecondX, cFirstY, cSecondY));
                                    vCount = 0;
                                }
                                hCount++;
                                if(vCount == 0 && hCount == 1){
                                    //set firstXY
                                    cFirstX = oneRoute.startEdgeX.at(j);
                                    cFirstY = oneRoute.startEdgeY.at(j);
                                }
                            }
                        }else{
                            if(oneRoute.startEdgeX.at(j) == oneRoute.endEdgeX.at(j)){
                                //now vertical
                                if(hCount != 0){
                                    cSecondX = oneRoute.endEdgeX.at(j-1);
                                    cSecondY = oneRoute.endEdgeY.at(j-1);
                                    combineOneRoute.startEdgeX.push_back(cFirstX);
                                    combineOneRoute.startEdgeY.push_back(cFirstY);
                                    combineOneRoute.endEdgeX.push_back(cSecondX);
                                    combineOneRoute.endEdgeY.push_back(cSecondY);
                                    combineOneRoute.size++;
                                    combineEdgeLengthList.push_back(manhattan_distance(cFirstX, cSecondX, cFirstY, cSecondY));
                                    cFirstX = oneRoute.startEdgeX.at(j);
                                    cFirstY = oneRoute.startEdgeY.at(j);
                                }
                                    cSecondX = oneRoute.startEdgeX.at(j);
                                    cSecondY = oneRoute.startEdgeY.at(j);
                                    combineOneRoute.startEdgeX.push_back(cFirstX);
                                    combineOneRoute.startEdgeY.push_back(cFirstY);
                                    combineOneRoute.endEdgeX.push_back(cSecondX);
                                    combineOneRoute.endEdgeY.push_back(cSecondY);
                                    combineOneRoute.size++;
                                    combineEdgeLengthList.push_back(manhattan_distance(cFirstX, cSecondX, cFirstY, cSecondY));
                            }else{
                                if(vCount != 0){
                                    cSecondX = oneRoute.endEdgeX.at(j-1);
                                    cSecondY = oneRoute.endEdgeY.at(j-1);
                                    combineOneRoute.startEdgeX.push_back(cFirstX);
                                    combineOneRoute.startEdgeY.push_back(cFirstY);
                                    combineOneRoute.endEdgeX.push_back(cSecondX);
                                    combineOneRoute.endEdgeY.push_back(cSecondY);
                                    combineOneRoute.size++;
                                    combineEdgeLengthList.push_back(manhattan_distance(cFirstX, cSecondX, cFirstY, cSecondY));
                                    cFirstX = oneRoute.startEdgeX.at(j);
                                    cFirstY = oneRoute.startEdgeY.at(j);
                                }
                                cSecondX = oneRoute.startEdgeX.at(j);
                                cSecondY = oneRoute.startEdgeY.at(j);
                                combineOneRoute.startEdgeX.push_back(cFirstX);
                                combineOneRoute.startEdgeY.push_back(cFirstY);
                                combineOneRoute.endEdgeX.push_back(cSecondX);
                                combineOneRoute.endEdgeY.push_back(cSecondY);
                                combineOneRoute.size++;
                                combineEdgeLengthList.push_back(manhattan_distance(cFirstX, cSecondX, cFirstY, cSecondY));
                            }
                            vCount = 0;
                            hCount = 0;
                        }
                    }
                   // oneRoute = combineOneRoute;
                   // newEdgeLengthList = combineEdgeLengthList;

                    for(int z = 0; z < oneRoute.size; z++){
                       // cout << "sx :" << oneRoute.startEdgeX.at(z) << "  sy :" << oneRoute.startEdgeY.at(z) << "  ex :" << oneRoute.endEdgeX.at(z) << "  ey :" << oneRoute.endEdgeY.at(z) << endl;
                    }

                    //todo: find mid-point(newXY) (in no snacking)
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
                }
                
               // printf("newX = %d, nexY = %d, mid_length = %d\n",newX,newY,mid_length);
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
                oneRoute = nullSetEdge;
               // delete oneRoute;
              //  cout << "one perfect matching route end" << endl;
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
                    break;
                }
            }else{
                stepY--;
                if(stepY <= s_pt1Y){
                    break;
                }
            }
            //s_pt1_Capacity += (int)gridCapacity[stepY][stepX];//742023
            s_pt1_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
        }
        //cout << "In pair 1.2: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
        while(stepX != secondX){
            if(stepX != s_pt1X){
                //s_pt1_Capacity += (int)gridCapacity[stepY][stepX]; //742023
                s_pt1_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
            }
            if(stepX < secondX){
                stepX++;
                if(stepX >= secondX){
                    break;
                }
            }else{
                stepX--;
                if(stepX <= secondX){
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
                    break;
                }
            }else{
                stepX--;
                if(stepX <= s_pt2X){
                    break;
                }
            }
            //s_pt2_Capacity += (int)gridCapacity[stepY][stepX];//742023
            s_pt2_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
        }
        //cout << "In pair 1.4: " << firstX << " " << firstY << " " << secondX << " " << secondY << endl;
        while(stepY != secondY){
            if(stepY != s_pt2Y){
                //s_pt2_Capacity += (int)gridCapacity[stepY][stepX];//742023
                s_pt2_Capacity += (int)(gridCapacity[stepY][stepX/10] / (int)pow(10, remainX(stepX)) % 10);
            }
            if(stepY < secondY){
                stepY++;
                if(stepY >= secondY){
                    break;
                }
            }else{
                stepY--;
                if(stepY <= secondY){
                    break;
                }
            }
        }//s_pt2 capacity end

        //set steinerXY  **********2 steiner not valid, then do other route
        
      //  cout << "s1 capacity: "<<s_pt1_Capacity<<"  s2 capacity: "<<s_pt2_Capacity<<endl;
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
           // steinerX = 0;
           // steinerY = 0;
            if(s_pt1_Capacity <= s_pt2_Capacity){
                steinerX = s_pt1X;
                steinerY = s_pt1Y;
            }else{
                steinerX = s_pt2X;
                steinerY = s_pt2Y;
            }
        }
        int routeOK2 = 0;
       // cout << "before routeOK 2"<< endl;
        //route last edges
        int mazeBoom = 0;
        while(routeOK2 == 0){
            if(maze == 0){
             //   cout << "pr last"<<endl;
                if(mazeBoom == 1){
                    cout << "pattern success 2!"<<endl;
                }
                routeOK2 = 1;
                if(firstX == secondX || firstY == secondY){
              //      cout << "last v/h"<<endl;
                    cx1 = firstX;
                    cy1 = firstY;
                    cx2 = secondX;
                    cy2 = secondY;
                    if(firstX == secondX){
                        if(firstY <= secondY){
                            for(int j = firstY; j <= secondY; j++){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX/10] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX/10] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }else{
                            for(int j = firstY; j >= secondY; j--){
                               // gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX/10] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX/10] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }
                    }else{
                        if(firstX <= secondX){
                            for(int j = firstX; j <= secondX; j++){
                                //gridCapacity[firstY][j]++;//742023
                                if(gridCapacity[firstY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[firstY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }else{
                            for(int j = firstX; j >= secondX; j--){
                                //gridCapacity[firstY][j]++;//742023
                                if(gridCapacity[firstY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[firstY][j] += (int)pow(10, remainX(j));
                                }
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
                            for(int j = firstY; j <= secondY; j++){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }else{
                            for(int j = secondY; j <= firstY; j++){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }
                    }else{
                        if(firstX <= secondX){
                            for(int j = firstX; j <= secondX; j++){
                                //gridCapacity[firstY][j]++;//742023
                                if(gridCapacity[firstY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[firstY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }else{
                            for(int j = secondX; j <= firstX; j++){
                                //gridCapacity[firstY][j]++;//742023
                                if(gridCapacity[firstY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[firstY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }
                    }
                    
                }else{
                 //   cout << "last steiner"<<endl;
                    cx1 = firstX;
                    cy1 = firstY;
                    cx2 = steinerX;
                    cy2 = steinerY;
                    if(firstX == steinerX){
                        if(firstY <= steinerY){
                            for(int j = firstY; j <= steinerY; j++){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }else{
                            for(int j = firstY; j >= steinerY; j--){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }
                    }else{
                        if(firstX <= steinerX){
                            for(int j = firstX; j <= steinerX; j++){
                                //gridCapacity[firstY][j]++;//742023
                                if(gridCapacity[firstY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[firstY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }else{
                            for(int j = firstX; j >= steinerX; j--){
                                //gridCapacity[firstY][j]++;//742023
                                if(gridCapacity[firstY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[firstY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }
                    }
                 //   cout << "after capacity 1"<<endl;
                    
                    oneClusterRoute.startEdgeX.push_back(cx1);
                    oneClusterRoute.startEdgeY.push_back(cy1);
                    oneClusterRoute.endEdgeX.push_back(cx2);
                    oneClusterRoute.endEdgeY.push_back(cy2);
                    oneClusterRoute.size++;
                    //newEdgeLengthList.push_back(manhattan_distance(cx1, cx2, cy1, cy2));
                  //  cout << "after add egde 1"<<endl;
                    cx1 = steinerX;
                    cy1 = steinerY;
                    cx2 = secondX;
                    cy2 = secondY;
                    if(steinerX == secondX){
                        if(steinerY <= secondY){
                            for(int j = steinerY; j <= secondY; j++){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }else{
                            for(int j = steinerY; j >= secondY; j--){
                                //gridCapacity[j][firstX]++;//742023
                                if(gridCapacity[j][firstX] / (int)pow(10, remainX(firstX)) % 10 == 0){
                                    gridCapacity[j][firstX] += (int)pow(10, remainX(firstX));
                                }
                            }
                        }
                    }else{
                        if(steinerX <= secondX){
                            for(int j = steinerX; j <= secondX; j++){
                                //gridCapacity[steinerY][j]++;//742023
                                if(gridCapacity[steinerY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[steinerY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }else{
                            for(int j = steinerX; j >= secondX; j--){
                                //gridCapacity[steinerY][j]++;//742023
                                if(gridCapacity[steinerY][j] / (int)pow(10, remainX(j)) % 10 == 0){
                                    gridCapacity[steinerY][j] += (int)pow(10, remainX(j));
                                }
                            }
                        }
                    }
                  //  cout << "after capacity 2"<<endl;
                    
                    oneClusterRoute.startEdgeX.push_back(cx1);
                    oneClusterRoute.startEdgeY.push_back(cy1);
                    oneClusterRoute.endEdgeX.push_back(cx2);
                    oneClusterRoute.endEdgeY.push_back(cy2);
                    oneClusterRoute.size++;
                 //   cout << "after add edge 2"<<endl;
                }
            }else{
                //maze routing
                //int gridArea = gridSize * gridSize;
                //unsigned char forMaze[gridArea];
               // cout << "before forMaze2:" << endl;
                int pOutBuffer[mazeArea/20];
              //  cout << "puffer boom" << endl;
                //int *pOutBuffer = malloc(sizeof(int) * gridArea);
                int to2DCount = 0;
                int toMfirstX = (int)firstX;
                int toMfirstY = (int)firstY;
                int toMsecondX = (int)secondX;
                int toMsecondY = (int)secondY;
                int mazeOffsetLX = 0;
                int mazeOffsetRX = 0;
                int mazeOffsetBY = 0;
                int mazeOffsetTY = 0;
                int twoPointArea = 0;
                //find twoPointArea
                int xLength = 0;
                int yLength = 0;
                int completeMaze = 0; // 1=pair linked/no solution, 0=not completed
                int mazeFirstX = -1;
                int mazeFirstY = -1;
                int mazeSecondX = -1;
                int mazeSecondY = -1;
                int minOffsetX = -1;
                int maxOffsetX = -1;
                int minOffsetY = -1;
                int maxOffsetY = -1;
                int wholeMazeRoute = 0;
                while(completeMaze != 1){
                    if(mazeArea == gridArea){
                        //gridsize <= 100
                        completeMaze = 1;
                        mazeFirstX = toMfirstX;
                        mazeFirstY = toMfirstY;
                        mazeSecondX = toMsecondX;
                        mazeSecondY = toMsecondY;
                        minOffsetX = 0;
                        maxOffsetX = 0;
                        minOffsetY = 0;
                        maxOffsetY = 0;
                        mazeOffsetLX = 0;
                        mazeOffsetRX = gridSize - 1;
                        mazeOffsetBY = 0;
                        mazeOffsetTY = gridSize - 1;
                    }else{
                       // cout << "gridSize > 100" << endl;
                        //gridsize > 100
                        //need to find offset***
                        //exit(0);
                        if(mazeFirstX == -1){
                            mazeFirstX = toMfirstX;
                            mazeFirstY = toMfirstY;
                            mazeSecondX = toMsecondX;
                            mazeSecondY = toMsecondY;
                        }
                        xLength = (mazeFirstX - mazeSecondX);
                        if(xLength < 0){
                            xLength *= -1;
                        }
                        xLength += 1;
                        yLength = (mazeFirstY - mazeSecondY);
                        if(yLength < 0){
                            yLength *= -1;
                        }
                        yLength += 1;
                        
                        twoPointArea = xLength * yLength;
                        cout << "twoPointArea = "<<twoPointArea << endl;
                        if(twoPointArea <= mazeArea){
                            //normal/last case (1 maze)
                            cout << "twoPointArea <= mazeArea" << endl;
                            completeMaze = 1;
                            if(mazeSecondX != toMsecondX || mazeSecondY != toMsecondY){
                                mazeFirstX = mazeSecondX;
                                mazeFirstY = mazeSecondY;
                                mazeSecondX = toMsecondX;
                                mazeSecondY = toMsecondY;
                            }
                        }else{
                            //exceptional case (n mazes)
                            //set immediate point
                            cout << "twoPointArea > mazeArea, not complete maze" << endl;
                            completeMaze = 0;
                            if(mazeFirstX != toMfirstX || mazeFirstY != toMfirstY){
                                mazeFirstX = mazeSecondX;
                                mazeFirstY = mazeSecondY;
                            }
                            //find new point xy
                            int lackX = (mazeFirstX - toMsecondX) + 1;
                            int lackY = (mazeFirstY - toMsecondY) + 1;
                            if(lackX > mazeSize){
                                mazeSecondX = mazeFirstX - (mazeSize - 1);
                                mazeSecondY = mazeFirstY;
                                xLength = mazeSize;
                            }else if(lackX < -mazeSize){
                                mazeSecondX = mazeFirstX + (mazeSize - 1);
                                mazeSecondY = mazeFirstY;
                                xLength = mazeSize;
                            }
                            if(lackY > mazeSize){
                                mazeSecondY = mazeFirstY - (mazeSize - 1);
                                mazeSecondX = mazeFirstX;
                                yLength = mazeSize;
                            }else if(lackY < -mazeSize){
                                mazeSecondY = mazeFirstY + (mazeSize - 1);
                                mazeSecondX = mazeFirstX;
                                yLength = mazeSize;
                            }
                        }
                        //offset for mazeXY
                        int lackOffsetX = mazeSize - xLength;
                        int lackOffsetY = mazeSize - yLength;
                        if(lackOffsetX < 0){
                            lackOffsetY += lackOffsetX*-1;
                            lackOffsetX = 0;
                        }
                        if(lackOffsetY < 0){
                            lackOffsetX += lackOffsetY*-1;
                            lackOffsetY = 0;
                        }
                      //  cout <<"mazeSize = "<< mazeSize << endl;
                     //   cout <<"lackOffsetX = "<< lackOffsetX << endl;
                      //  cout <<"lackOffsetY = "<< lackOffsetY << endl;
                     //   cout <<"mazeFirstX = "<< mazeFirstX << endl;
                     //   cout <<"mazeSecondX = "<< mazeSecondX << endl;
                        minOffsetX = (mazeFirstX >= mazeSecondX) ? mazeSecondX : mazeFirstX;
                        maxOffsetX = (mazeFirstX >= mazeSecondX) ? mazeFirstX : mazeSecondX;
                    //    cout <<"mazeFirstY = "<< mazeFirstY << endl;
                    //    cout <<"mazeSecondY = "<< mazeSecondY << endl;
                   //     cout <<"minOffsetX = "<< minOffsetX << endl;
                   //     cout <<"maxOffsetX = "<< maxOffsetX << endl;
                        minOffsetY = (mazeFirstY >= mazeSecondY) ? mazeSecondY : mazeFirstY;
                        maxOffsetY = (mazeFirstY >= mazeSecondY) ? mazeFirstY : mazeSecondY;
                    //    cout <<"minOffsetY = "<< minOffsetY << endl;
                    //    cout <<"maxOffsetY = "<< maxOffsetY << endl;
                        //find Offset
                    //    cout <<"gridSize = "<< gridSize << endl;
                    //    cout <<"maxOffsetX + ceil(lackOffsetX/2) = "<< maxOffsetX + ceil((double)lackOffsetX/2) << endl;
                        if(minOffsetX - ceil((double)lackOffsetX/2) < 0){
                       //     cout << "x1" << endl;
                            mazeOffsetLX = 0;
                            mazeOffsetRX = maxOffsetX + (lackOffsetX - minOffsetX);
                        }else if(maxOffsetX + ceil((double)lackOffsetX/2) > gridSize - 1){
                       //     cout << "x2" << endl;
                            mazeOffsetRX = gridSize - 1;
                            mazeOffsetLX = minOffsetX - (lackOffsetX - ((gridSize - 1) - maxOffsetX));
                        }else{
                     //       cout << "x3" << endl;
                            mazeOffsetLX = minOffsetX - ceil((double)lackOffsetX/2);
                            mazeOffsetRX = maxOffsetX + floor((double)lackOffsetX/2);
                        }
                        if(minOffsetY - ceil((double)lackOffsetY/2) < 0){
                     //       cout << "y1" << endl;
                            mazeOffsetBY = 0;
                            mazeOffsetTY = maxOffsetY + (lackOffsetY - minOffsetY);
                        }else if(maxOffsetY + ceil((double)lackOffsetY/2) > gridSize - 1){
                       //     cout << "y2" << endl;
                            mazeOffsetTY = gridSize - 1;
                            mazeOffsetBY = minOffsetY - (lackOffsetY - ((gridSize - 1) - maxOffsetY));
                        }else{
                       //     cout << "y3" << endl;
                        //    cout << "ceil(lackOffsetY/2) = " << ceil((double)lackOffsetY/2) <<endl;
                       //     cout << "floor(lackOffsetY/2) = " << floor((double)lackOffsetY/2) <<endl;
                       //     cout <<"minOffsetY = "<< minOffsetY << endl;
                       //     cout <<"maxOffsetY = "<< maxOffsetY << endl;
                            mazeOffsetBY = minOffsetY - ceil((double)lackOffsetY/2);
                            mazeOffsetTY = maxOffsetY + floor((double)lackOffsetY/2);
                        }
                    }
                 //   cout <<"mazeOffsetBY = "<< mazeOffsetBY << endl;
                 //   cout <<"mazeOffsetTY = "<< mazeOffsetTY << endl;
                  //  cout <<"mazeOffsetLX = "<< mazeOffsetLX << endl;
                  //  cout <<"mazeOffsetRX = "<< mazeOffsetRX << endl;
                  //  cout << "before forMaze2:" << endl;
                    //cout <<"minOffsetY = "<< minOffsetY << endl;
                    // cout <<"minOffsetY + mazeOffsetBY = "<< minOffsetY + mazeOffsetBY<<"   maxOffsetY + mazeOffsetTY = "<<maxOffsetY + mazeOffsetTY<< endl;
                    //cout <<"minOffsetX + mazeOffsetLX = "<< minOffsetX + mazeOffsetLX<<"   maxOffsetX + mazeOffsetRX = "<<maxOffsetX + mazeOffsetRX<< endl;
                 //   cout <<"mazeArea = " << mazeArea << endl;
                    for(int j = mazeOffsetBY; j <= mazeOffsetTY; j++){
                        for(int k = mazeOffsetLX; k <= mazeOffsetRX; k++){
                            //cout << "";
                            //cout << "j = "<<j<<"  k = "<< k<<endl;
                            //if(gridCapacity[j][k] == 0){
                            if(gridCapacity[j][k/10] / (int)pow(10, remainX(k)) % 10 == 0){
                                forMaze[to2DCount] = 1; 
                            }else{
                                forMaze[to2DCount] = 0;
                            }
                            if(j==mazeFirstY&&k==mazeFirstX){
                                forMaze[to2DCount] = 1;
                            }
                            if(j==mazeSecondY&&k==mazeSecondX){
                                forMaze[to2DCount] = 1;
                            }
                            to2DCount++;
                        // cout << "forMaze count = " << to2DCount << endl;
                        }
                    }
                  //  cout << "formaze boom";
                  //  printf("\n");
                    to2DCount = 0;
                    for(int j = mazeOffsetBY; j <= mazeOffsetTY; j++){
                        for(int k = mazeOffsetLX; k <= mazeOffsetRX; k++){
                        // printf("%d ", forMaze[to2DCount]);
                            to2DCount++;
                        }
                    // printf("\n");
                    }
                    int mazeYLength = (mazeOffsetTY - mazeOffsetBY) + 1;
                    int mazeXLength = (mazeOffsetRX - mazeOffsetLX) + 1;
                    int mazeNewArea = mazeYLength * mazeXLength;
                    //

                    
                 //   printf("2:a fx=%d, fy=%d, sx=%d, sy=%d, mazeXLength=%d, mazeYLength=%d, mazeNewArea = %d\n", mazeFirstX - mazeOffsetLX,mazeFirstY- mazeOffsetBY,mazeSecondX - mazeOffsetLX, mazeSecondY- mazeOffsetBY, mazeXLength, mazeYLength, mazeNewArea);
                    int mazeSuccess = AStarFindPath(mazeFirstX - mazeOffsetLX, mazeFirstY - mazeOffsetBY, mazeSecondX - mazeOffsetLX, mazeSecondY - mazeOffsetBY, forMaze, mazeXLength, mazeYLength, pOutBuffer , mazeNewArea/4);
                    if(mazeSuccess == -1){
                        printf("no path from (%d, %d) to (%d, %d)\n", toMfirstX, toMfirstY, toMsecondX, toMsecondY);
                        //todo: overlap/game over
                        for(int k = 0; k < wholeMazeRoute; k++){
                            oneClusterRoute.startEdgeX.pop_back();
                            oneClusterRoute.startEdgeY.pop_back();
                            oneClusterRoute.endEdgeX.pop_back();
                            oneClusterRoute.endEdgeY.pop_back();
                            oneClusterRoute.size--;
                        }
                        maze = 0;
                        mazeBoom = 1;
                        completeMaze = 1;
                    }else{
                        if(completeMaze == 1){
                            routeOK2 = 1;
                        }
                     //   printf("Maze success from (%d, %d) to (%d, %d)\n", mazeFirstX, mazeFirstY, mazeSecondX, mazeSecondY);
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
                                mFirstX = mazeFirstX;
                                mFirstY = mazeFirstY;
                                mSecondX = (pOutBuffer[j+1] % mazeXLength) + mazeOffsetLX;
                                mSecondY = (pOutBuffer[j+1] / mazeYLength) + mazeOffsetBY;
                                //gridCapacity[mFirstY][mFirstX]++;
                                if(gridCapacity[mFirstY][mFirstX] / (int)pow(10, remainX(mFirstX)) % 10 == 0){
                                    gridCapacity[mFirstY][mFirstX] += (int)pow(10, remainX(mFirstX));
                                }
                                if(mFirstX == mSecondX){
                                    vOrH = 0;
                                }else{
                                    vOrH = 1;
                                }
                                msX = mFirstX;
                                msY = mFirstY;
                                meX = mSecondX;
                                meY = mSecondY;
                              //  printf("start forming edge: msx:%d msy:%d mex:%d mey:%d\n",msX,msY,meX,meY);
                            }else{
                                mFirstX = (pOutBuffer[j] % mazeXLength) + mazeOffsetLX;
                                mFirstY = (pOutBuffer[j] / mazeYLength) + mazeOffsetBY;
                                mSecondX = (pOutBuffer[j+1] % mazeXLength) + mazeOffsetLX;
                                mSecondY = (pOutBuffer[j+1] / mazeYLength) + mazeOffsetBY;
                            }
                            //gridCapacity[mSecondY][mSecondX]++;
                            if(gridCapacity[mSecondY][mSecondX] / (int)pow(10, remainX(mSecondX)) % 10 == 0){
                                    gridCapacity[mSecondY][mSecondX] += (int)pow(10, remainX(mSecondX));
                                }
                            
                            if(vOrH == 0){
                                if(mFirstX != mSecondX){
                                    //vertical end edge and to horizontal
                                    oneClusterRoute.startEdgeX.push_back(msX);
                                    oneClusterRoute.startEdgeY.push_back(msY);
                                    oneClusterRoute.endEdgeX.push_back(meX);
                                    oneClusterRoute.endEdgeY.push_back(meY);
                                    oneClusterRoute.size++;
                                    wholeMazeRoute++;
                                    if(msX != meX && msY != meY){
                                        cout << "error 1b"<<endl;
                                        exit(0);
                                    }
                                 //   cout << "vertical" << endl;
                                 //   printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,meX,meY);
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
                                    oneClusterRoute.startEdgeX.push_back(msX);
                                    oneClusterRoute.startEdgeY.push_back(msY);
                                    oneClusterRoute.endEdgeX.push_back(meX);
                                    oneClusterRoute.endEdgeY.push_back(meY);
                                    oneClusterRoute.size++;
                                    wholeMazeRoute++;
                                    if(msX != meX && msY != meY){
                                        cout << "error 2b"<<endl;
                                        exit(0);
                                    }
                                  //  cout << "horizontal" << endl;
                                 //   printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,meX,meY);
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
                                oneClusterRoute.startEdgeX.push_back(msX);
                                oneClusterRoute.startEdgeY.push_back(msY);
                                oneClusterRoute.endEdgeX.push_back(mSecondX);
                                oneClusterRoute.endEdgeY.push_back(mSecondY);
                                oneClusterRoute.size++;
                                wholeMazeRoute++;
                                if(msX != meX && msY != meY){
                                        cout << "error 3b"<<endl;
                                        exit(0);
                                    }
                              //  cout << "j = mazeS - 2" << endl;
                              //  printf("edge:(%d,%d) to (%d,%d)\n", msX,msY,mSecondX,mSecondY);
                                break;
                            }
                        }  
                    }
                }
            }
        }
        //print edge
        //cout << "cluster 0 edges: size = " << oneClusterRoute.size << endl;

        for(int j = 0; j < oneClusterRoute.size; j++){
           //cout << "EDGE " << oneClusterRoute.startEdgeX.at(j) << " " << oneClusterRoute.startEdgeY.at(j) << " " << oneClusterRoute.endEdgeX.at(j) << " " << oneClusterRoute.endEdgeY.at(j) << " " << endl;
        }
        cout << "before finish one cluster"<<endl;
        fprintf(out_file, "TAP %d\n", i);
        fprintf(out_file, "PINS %d\n", cluster[i].size);
        for (int j = 0; j < cluster[i].size; j++) {
            // printf("PIN %d\n", tapPin[i][j]);
            fprintf(out_file, "PIN %d\n", cluster[i].listPID.at(j));
        }
        fprintf(out_file, "ROUTING %d\n", oneClusterRoute.size);
        for(int j = 0; j < oneClusterRoute.size; j++){
            fprintf(out_file, "EDGE %d %d %d %d\n", oneClusterRoute.startEdgeX.at(j), oneClusterRoute.startEdgeY.at(j), oneClusterRoute.endEdgeX.at(j), oneClusterRoute.endEdgeY.at(j));
            totalWireLength += manhattan_distance(oneClusterRoute.startEdgeX.at(j), oneClusterRoute.endEdgeX.at(j), oneClusterRoute.startEdgeY.at(j), oneClusterRoute.endEdgeY.at(j));
        }
        //cout << "cluster[i].tapId = "<<cluster[i].tapId<<endl;
        //allTapWithEdge[cluster[i].tapId] = nullSetEdge;
        //cout << "cluster[i].tapId = "<<cluster[i].tapId<<endl;
        //allTapWithEdge[cluster[i].tapId] = oneClusterRoute;
        cout << "finish one cluster"<<endl;
    }//one cluster route end
    /*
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
    }*/
    fclose(out_file);
    cout << "\nprogram end\n";
    auto endTime = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(endTime-startTime);
    cout << "runtime: "<< (double)duration.count()/1000000<<"s"<<endl;
    cout << "totalWireLength = " << totalWireLength << endl;
    cout << "maze area = " << mazeArea <<endl;
    exit(0);
    return 0;
}