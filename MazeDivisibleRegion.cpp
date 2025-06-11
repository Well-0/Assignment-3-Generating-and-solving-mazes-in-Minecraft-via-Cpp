// MazeDivisibleRegion represents a rectangular area within the maze
// that can be recursively divided. I figured it's best we can abstract
// this away into its own class to keep the MazeGenerator simpler to read and
// debug. It was a pain to work out what went wrong witht hat many LOC
// so now we just focus on the higher level logic...
class MazeDivisibleRegion {
public:
    // all the boundries are inclusive so we dont need to work within
    int startRow;
    int endRow; 
    int startCol;
    int endCol;
    bool dividedHorizontally; // true if this region was created by horizontal division of parent region, aka its a h submaze

    // Default constructor.
    // this will be called when we create the intiial region which is basicaly yhe whole maze.
    MazeDivisibleRegion() {
        startRow = 0;
        endRow = 0;
        startCol = 0;
        endCol = 0;
        dividedHorizontally = false;
    }

    // Constructor to create a new divisible region:
    // divH=whether this region was created by horizontal division, tho should
    // it be true? -- it should always be the case when using this constructor
    // unless via vericall regions
    MazeDivisibleRegion(int sr, int er, int sc, int ec, bool divH = false) {
        startRow = sr;
        endRow = er;
        startCol = sc;
        endCol = ec;
        dividedHorizontally = divH;
    }
    
    // Check if this region can be divided further
    // Returns false when empty space has length or width equal to single cell
    // explained here: https://weblog.jamisbuck.org/2011/1/12/maze-generation-recursive-division-algorithm
    bool canBeDivided() const {
        int emptyHeight = endRow - startRow - 1;
        int emptyWidth = endCol - startCol - 1;
        return emptyHeight > 1 && emptyWidth > 1;
    }
    
    // Get the dimensions of the empty space within this region
    int getEmptyHeight() const {
        return endRow - startRow - 1;
    }
    
    int getEmptyWidth() const {
        return endCol - startCol - 1;
    }
    
    // Create two sub-regions from horizontal division at given wall row
    void createHorizontalSubRegions(int wallRow, MazeDivisibleRegion& topRegion, MazeDivisibleRegion& bottomRegion) const {
        topRegion = MazeDivisibleRegion(startRow, wallRow, startCol, endCol, true);
        bottomRegion = MazeDivisibleRegion(wallRow, endRow, startCol, endCol, true);
    }
    
    // Create two sub-regions from vertical division at given wall column  
    void createVerticalSubRegions(int wallCol, MazeDivisibleRegion& leftRegion, MazeDivisibleRegion& rightRegion) const {
        leftRegion = MazeDivisibleRegion(startRow, endRow, startCol, wallCol, false);
        rightRegion = MazeDivisibleRegion(startRow, endRow, wallCol, endCol, false);
    }

    // Check if this is the entire maze which is the sane as the original region
    // or should we add a z-depth or something and simply use that to check if
    // we're looking at the parent node of the region, which is always the whole maze???
    bool isEntireMaze(int mazeHeight, int mazeWidth) const {
      return startRow == 0 && endRow == mazeHeight - 1 &&
             startCol == 0 && endCol == mazeWidth - 1;
    }
};