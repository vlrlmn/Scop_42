#ifndef FILE_PARSE_HPP
#define FILE_PARSE_HPP

#include <vector>
#include <string>
#include <sstream>
#include <fstream>

struct VertexPosition {
    float x;
    float y;
    float z;
};

struct TextureCoordinate {
    float u;
    float v;
};

struct SurfaceNormal {
    float x;
    float y;
    float z;
};

struct FaceCorner {
    int positionIndex;
    int textureCoordinateIndex;
    int normalIndex;
    
    FaceCorner():
    positionIndex(-1),
    textureCoordinateIndex(-1),
    normalIndex(-1)
    {
    }
};

struct Face {
    std::vector<FaceCorner> faceCorner;
};

struct ObjModel {
    std::vector<VertexPosition> positions;
    std::vector<TextureCoordinate> textureCoordinates;
    std::vector<SurfaceNormal> normals;
    std::vector<Face> faces;
};

class ObjParser {
    public:
        ObjModel load(const std::string& fileName) const;
    private:
        void parseLine( std::string line, ObjModel& model) const;
        Face readFace(std::istringstream& words, const ObjModel &model) const;
        FaceCorner readFaceCorner(const std::string& token, const ObjModel& model) const;
};

#endif
