#ifndef OBJ_MODEL_H
#define OBJ_MODEL_H

#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include "GraphicsUtils.h"

class OBJModel
{
private:
    struct Vec3 { float x, y, z; };
    struct FaceVertex { int v, vn; };

    std::vector<Vec3> verts;
    std::vector<Vec3> norms;
    std::vector<std::vector<FaceVertex>> faces;

public:
    void load(const char *path)
    {
        verts.clear();
        norms.clear();
        faces.clear();

        std::ifstream file(path);
        std::string line;
        while (std::getline(file, line))
        {
            std::istringstream iss(line);
            std::string type;
            iss >> type;
            if (type == "v")
            {
                Vec3 v;
                iss >> v.x >> v.y >> v.z;
                verts.push_back(v);
            }
            else if (type == "vn")
            {
                Vec3 n;
                iss >> n.x >> n.y >> n.z;
                norms.push_back(n);
            }
            else if (type == "f")
            {
                std::vector<FaceVertex> face;
                std::string token;
                while (iss >> token)
                {
                    FaceVertex fv = {0, 0};
                    size_t s1 = token.find('/');
                    size_t s2 = token.rfind('/');
                    fv.v = std::stoi(token.substr(0, s1)) - 1;
                    if (s2 != std::string::npos && s2 + 1 < token.size())
                        fv.vn = std::stoi(token.substr(s2 + 1)) - 1;
                    face.push_back(fv);
                }
                faces.push_back(face);
            }
        }
    }

    void draw(float x, float y, float z, float scale, float r, float g, float b, bool isShadow = false) const
    {
        if (!isShadow)
        {
            setMetalMaterial();
            glDisable(GL_TEXTURE_2D);
            glColor3f(r, g, b);
        }

        glPushMatrix();
        glTranslatef(x, y, z);
        glScalef(scale, scale, scale);

        for (size_t i = 0; i < faces.size(); i++)
        {
            glBegin(GL_POLYGON);
            for (size_t j = 0; j < faces[i].size(); j++)
            {
                int vnIdx = faces[i][j].vn;
                int vIdx = faces[i][j].v;
                if (!isShadow && vnIdx >= 0 && vnIdx < (int)norms.size())
                    glNormal3f(norms[vnIdx].x, norms[vnIdx].y, norms[vnIdx].z);
                if (vIdx >= 0 && vIdx < (int)verts.size())
                    glVertex3f(verts[vIdx].x, verts[vIdx].y, verts[vIdx].z);
            }
            glEnd();
        }

        glPopMatrix();
        if (!isShadow)
            glEnable(GL_TEXTURE_2D);
    }
};

#endif
