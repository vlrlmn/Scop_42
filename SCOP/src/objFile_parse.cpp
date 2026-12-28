
#include "objFileParse.hpp"

ObjModel ObjParser::load(const std::string& fileName) const {
    std::ifstream file(fileName.c_str());

    if (!file)
        throw std::runtime_error("Cannot open file");
    
    ObjModel model;
    std::string line;

    while(std::getline(file, line)) {
        parseLine(line, model);
    }

    if (file.bad())
        throw std::runtime_error("Error reading file");
    return model;
}

void ObjParser::parseLine( std::string line, ObjModel& model) const{
    std::istringstream words(line);
    std::string keyword;

    if (!(words >> keyword))
        return;
    if (keyword == "v") {
        VertexPosition position;
        if (!(words >> position.x >> position.y >> position.z))
            throw std::runtime_error("Invalid vertex");
        
        model.positions.push_back(position)
    }
    else if (keyword == "vt") {
        TextureCoordinate coordinate;
        if (!(words >> coordinate.u >> coordinate.v))
            throw std::runtime_error("Invalid coordinates");
        
        model.textureCoordinates.push_back(coordinate);
    }
    else if (keyword == "vn"){
        SurfaceNormal normal;
        if (!(words >> normal.x >> normal.y >> normal.z))
            throw std::runtime_error("Invalid coordinates");
        model.normals.push_back(normal);
    }
}

Face ObjParser::readFace(std::istringstream& words, const ObjModel &model) const {
    Face face;
    std::string token;

    while (words >> token) {
        if (token[0] == '#')
            break;
        
        FaceCorner corner = readFaceCorner(token, model);

        face.faceCorner.push_back(corner);
    }
    if (face.faceCorner.size() < 3)
        throw std::runtime_error("Invalid face");

    return face;
}

FaceCorner ObjParser::readFaceCorner(const std::string& token, const ObjModel& model) const {
    FaceCorner corner;

    return corner;
}
