/*
 * Ref. 1 - Book - GPU Pro 3 - Chapter - Near Field Global Illuimation
 * Ref. 2 - Book - Focus On 3D Model - Chapter 4
*/

#include "objmodelstructs.h"
#include "boundingvolume.h"


const char *paths[MAX_OBJECTS] =
        { 
            "./MEDIA/objects/color-box.obj",            //color-box
            "./MEDIA/objects/elephant-gallop.obj"       // elephant-gallop
        };

const char *atlas_paths[MAX_OBJECTS] =
        {
            "./MEDIA/objects/color-box-atlas.obj",      //color-box-atlas
            "./MEDIA/objects/elephant-gallop-atlas.obj" // elephant-gallop-atlas
        };



Vertex convertToVector(const std::string& token1, const std::string& token2, const std::string& token3)
{
   return Vertex(   
                    static_cast<float>(atof(token1.c_str())),
                    static_cast<float>(atof(token2.c_str())),
                    static_cast<float>(atof(token3.c_str()))
                );
}


TexCoord convertToTexCoord(const std::string& token1, const std::string& token2)
{
   return TexCoord(
                    static_cast<float>(atof(token1.c_str())),
                    static_cast<float>(atof(token2.c_str()))
                  );
}

unsigned int AddGroup(const std::string& name)
{
    Group group;
    group.name = name;

    mGroups.push_back(group);

    return mGroups.size()-1;
}

unsigned int FindOrAddMaterial(const std::string& name)
{
    // debug
    //fprintf(gpFile, "\t\tEenteing - FindOrAddMaterial(const std::string& name)\n");

    for (unsigned int i = 0; i < mMaterials.size(); i++)
    {
        if (!name.compare(mMaterials.at(i).name))
        {
            //fprintf(gpFile, "\t\tExitting - FindOrAddMaterial(const std::string& name)\n");
            return i;
        }
    }

    // did not find material
    //fprintf(gpFile, "\t\t\tFindOrAddMaterial(): can't find material %s\n", name.c_str());

    //fprintf(gpFile, "\t\tExitting - FindOrAddMaterial(const std::string& name)\n");

    return 0;
}


std::string DirName(std::string path)
{
   size_t found;
   
   found = path.find_last_of("/\\");
   std::string folder = (found!=std::string::npos)?path.substr(0, found) : "";
   
   return folder;
}


unsigned int FindOrAddTexture(std::string file)
{
    //fprintf(gpFile, "\t\tEntering - FindOrAddTexture(std::string file)\n");

    // check whether a texture with this filename has already been loaded
    for(unsigned int i = 0; i < mTextures.size(); i++)
    {
        if (!file.compare(mTextures.at(i).filename))
        {
            // found texture !
            //fprintf(gpFile, "\t\tExitting - FindOrAddTexture(std::string file)\n");
            return i;
        }
    }

    // did not find texture
    // load it

    Texture tex;
    int width, height;
    
    tex.filename    = file;
    tex.id          = LoadTexture(file.c_str());
    //tex.width     = width;
    //tex.height    = height;

    mTextures.push_back(tex);

    //fprintf(gpFile, "\t\tExitting - FindOrAddTexture(std::string file)\n");

    return (mTextures.size()-1);
}

unsigned int AddSubGroup(const std::string& name, int index)
{
    SubGroup sgroup;
    sgroup.name = name;

    mGroups.at(index).subGroup.push_back(sgroup);

    return mGroups.at(index).subGroup.size()-1;
}

void ReadMTL(std::string file)
{   
   // code

   // debug
   //fprintf(gpFile, "\t\tEntering - ReadMTL(std::string file)\n");

    std::string dirObj = DirName(mPathModel);
    std::string dirMtl = DirName(file);
    std::string mtlfile = dirObj+"/"+file;

    std::ifstream inFile(mtlfile.c_str());
    
    if (!inFile)
    {
        fprintf(gpFile, "\t\t.mtl File Could Not Be Loaded.\n");
        return;
    }

    Material defaultMaterial = mMaterials.at(0);
    
    // now read in the data
    std::string line;
    while (getline(inFile, line))
    {
        std::stringstream lineStream(line);
        std::string token;
        std::vector<std::string> tokens;

        // get all tokens
        while (lineStream >> token)
        {
            tokens.push_back(token);
        }

        // if there are tokens
        if (!tokens.empty())
        {
            // process tokens

            if (!tokens.at(0).compare("newmtl"))
            {
                // tokens size > 1
                mMaterials.push_back(defaultMaterial);
                mMaterials.back().name = tokens.at(1);
                //fprintf(gpFile, "usemtl - %s\n",  tokens.at(1).c_str());
            }
            // ambient reflectivity
            else if (!tokens.at(0).compare("Ka"))
            {
                // tokens size > 3
                mMaterials.back().ambient[0] = GLfloat(atof(tokens.at(1).c_str()));
                mMaterials.back().ambient[1] = GLfloat(atof(tokens.at(2).c_str()));
                mMaterials.back().ambient[2] = GLfloat(atof(tokens.at(3).c_str()));
            }
            // diffuse reflectivity
            else if (!tokens.at(0).compare("Kd"))
            {
                // tokens size > 3
                mMaterials.back().diffuse[0] = GLfloat(atof(tokens.at(1).c_str()));
                mMaterials.back().diffuse[1] = GLfloat(atof(tokens.at(2).c_str()));
                mMaterials.back().diffuse[2] = GLfloat(atof(tokens.at(3).c_str()));
            }
            // specular reflectivity
            else if (!tokens.at(0).compare("Ks"))
            {
                // tokens size > 3
                mMaterials.back().specular[0] = GLfloat(atof(tokens.at(1).c_str()));
                mMaterials.back().specular[1] = GLfloat(atof(tokens.at(2).c_str()));
                mMaterials.back().specular[2] = GLfloat(atof(tokens.at(3).c_str()));
            }
            // diffuse texture map
            else if (!tokens.at(0).compare("map_Kd"))
            {
                // size > 1
                mMaterials.back().index_map_Kd = FindOrAddTexture(tokens.at(1));
                mMaterials.back().has_map_Kd   = true;
            }
            // specular texture map
            else if (!tokens.at(0).compare("map_Ks"))
            {
                // size > 1
                mMaterials.back().index_map_Ks = FindOrAddTexture(tokens.at(1));
                mMaterials.back().has_map_Ks   = true;
            }
            // normal map / bump map
            else if (!tokens.at(0).compare("map_bump"))
            {
                // size > 1
                mMaterials.back().index_map_bump = FindOrAddTexture(tokens.at(1));
                mMaterials.back().has_map_bump   = true;

                m_bNeedTangents = true;
            }
        }
    }

    // debug
    //fprintf(gpFile, "\t\tExitting - ReadMTL(std::string file)\n");
}


GLvoid addAtlasTextureCoordinates(std::string file)
{
    mAtlasTexCoords.push_back(TexCoord(0, 0));

    /* open file */
    std::ifstream inFile(file.c_str());
    if (!inFile)
    {
        fprintf(gpFile, "addAtlasTextureCoordinates(.) filed. can't open data file.\n");
        return;
    }

    mPathAtlas = file;

    //fprintf(gpFile, "Adding atlas texture coordinates: %s\n", file.c_str());

    std::string line, token;
    std::stringstream lineStream;
    std::vector<std::string> tokens;

    int currentFace = 0; // no face read in yet
    std::stringstream strStream;
    std::string vertexToken;

    /* read in file */
    while (getline(inFile, line))
    {
        // A line was read successfully, so you can process it
        // If you want to tokenize the line use a string stream:
        lineStream.clear();
        lineStream.str(line);
        tokens.clear();

        // get all tokens
        while (lineStream >> token)
        {
            tokens.push_back(token);
        }

        // if there are tokens
        if (!tokens.empty())
        {
            // process tokens

            // vt: vertex atlas texture coordinate
            if (!tokens.at(0).compare("vt"))
            {
                assert(tokens.size()>=3);
                mAtlasTexCoords.push_back(convertToTexCoord(tokens.at(1), tokens.at(2)));

                m_bHasAtlasTexcoords = true;
                
                // debug
                //fprintf(gpFile, "%d\n", (int)mAtlasTexCoords.size());
            }
            // f: face
            else if (!tokens.at(0).compare("f"))
            {
                // debug
               // fprintf(gpFile, "f detected\n");

                // for a triangle there must be 3 further tokens
                assert(tokens.size()>3);

                /* looking for:
                f v/vt    v/vt    v/vt
                */

                // create triangles from polygons with more than 3 vertices:
                // number of triangles = num(tokens after "f") - 2
                int numTriangles = tokens.size()-1-2;

                // detected numTriangles new faces

                for (int t=0; t<numTriangles; t++)
                {
                    currentFace++;
                    // access the current face in the following with
                    //mTriangles->at(currentFace)

                    int tokenIndices[] = {1, 2+t, 3+t};

                    for (int vertex=1; vertex<=3; vertex++)
                    {
                        strStream.clear();
                        strStream.str(tokens.at(tokenIndices[vertex-1]));

                        //debug
                        //fprintf(gpFile, "processing : \n", tokens.at(vertex));
                        int count = 0;
                        while (getline(strStream, vertexToken, '/'))
                        {
                            if (!vertexToken.empty())
                            {
                                if (count == 1) // vt detected
                                {
                                    if (mTriangles.size() >= unsigned int(currentFace+1))
                                    mTriangles.at(currentFace).vatIndices[vertex-1] = atoi(vertexToken.c_str());
                                }
                            }
                            count++;
                        }
                    } // done with triangle
                } // end triangles
            }  // end f
        }
    }

    // debug
    //fprintf(gpFile, "done.\n");
}

bool LoadObj(std::string file, int index, Model *models)
{
    void printLog(void);
    void sortArrays(void);
    void generateTangents(void);
    void prepareToRender(int, Model *models);
    void computeOriginalAABB(void);
    void updateCurrentAABB(int);

    // code

    // debug 
    //fprintf(gpFile, "\tEntering - LoadObj(std::string file, int index)\n");
    //fprintf(gpFile, "\tFile %s\n", file.c_str());

    // objlog
    //fprintf(objlog, "Model Index %d\n", index);

    // open file
    FILE *fp = fopen(file.c_str(), "rt");
    if (!fp)
    {
        fprintf(gpFile, "Could Not Open Obj File.Exitting Now...\n");
        return false;
    }

    // model data
    mPathModel = file;

    Vertex      dummyVector;
    TexCoord    dummyTexcoord;
    Triangle    dummyTriangle;

    mVertices.push_back(dummyVector);
    mNormals.push_back(dummyVector);
    mTexcoords.push_back(dummyTexcoord);
    mTriangles.push_back(dummyTriangle);

    // make a default group
    // obj spec: The default group name is default
    unsigned int currentGroupIndex    = AddGroup("default");
    unsigned int currentSubGroupIndex = 0;

    // group size > 0
    unsigned int currentMaterialIndex = 0; // default material

    // set default material
    Material defaultMaterial;
    defaultMaterial.name                = "default";
    defaultMaterial.id                  = 0;
    defaultMaterial.diffuse[0]          = 0.8f;
    defaultMaterial.diffuse[1]          = 0.8f;
    defaultMaterial.diffuse[2]          = 0.8f;
    defaultMaterial.diffuse[3]          = 1.0f;
    defaultMaterial.ambient[0]          = 0.2f;
    defaultMaterial.ambient[1]          = 0.2f;
    defaultMaterial.ambient[2]          = 0.2f;
    defaultMaterial.ambient[3]          = 1.0f;
    defaultMaterial.specular[0]         = 0.0f;
    defaultMaterial.specular[1]         = 0.0f;
    defaultMaterial.specular[2]         = 0.0f;
    defaultMaterial.specular[3]         = 1.0f;

    defaultMaterial.has_map_Kd          = false;
    defaultMaterial.has_map_Ks          = false;
    defaultMaterial.has_map_bump        = false;
    defaultMaterial.index_map_Kd        = 0;
    defaultMaterial.index_map_Ks        = 0;
    defaultMaterial.index_map_bump      = 0;
    mMaterials.push_back(defaultMaterial);

    m_bNeedTangents = false;
    m_bHasTangents  = false;

    char cLine[256]; // aline of the obj file

    // read until we hit the end of file 
    while (!feof(fp))
    {
        // check the first char in the line
        GLint iStart = fgetc(fp);

       // if the first letter is v, it is either a vertex, a tex coord or a normal
        if (iStart == 'v')
        {
            // get the second char
            GLint iNext = fgetc(fp);
            vec3 vTemp;
            vec2 tTemp;

            // v: vertex
            if (iNext == ' ' || iNext == '\t')
            {
                //read the whole line to advance
                fgets(cLine, 256, fp);

                // get the vertex coords
                sscanf(cLine, " %f %f %f", &vTemp[0], &vTemp[1], &vTemp[2]);
                // add to the vertex array
                mVertices.push_back(vTemp);

                // debug
                //fprintf(gpFile, "%f\t%f\t%f\t\n", vTemp[0], vTemp[1], vTemp[2]);
            }
            // vt: vertex texture coordinate
            else if (iNext == 't')
            {
                //read the whole line to advance
                fgets(cLine, 256, fp);

                // get the vertex coords
                sscanf(cLine, " %f %f", &tTemp[0], &tTemp[1]);
                // add to the vertex array
                mTexcoords.push_back(tTemp);

                m_bHasTexCoords = true;

                // debug
                //fprintf(gpFile, "%f\t%f\t\n", tTemp[0], tTemp[1]);
            }
            // vn:: vertex normal
            else if(iNext == 'n')
            {
                //read the whole line to advance
                fgets(cLine, 256, fp);

                // get the vertex coords
                sscanf(cLine, " %f %f %f", &vTemp[0], &vTemp[1], &vTemp[2]);
                // add to the vertex array
                mNormals.push_back(vTemp);

                m_bHasNormals = true;

                // debug
                fprintf(gpFile, "%f\t%f\t%f\t\n", vTemp[0], vTemp[1], vTemp[2]);
            }
            // not supported
            else
            {
                // scan the line and discard it
                fgets(cLine, 256, fp);
            }
        }   
        // f: face
        else if (iStart == 'f')
        {
            // temp buffer ro hold vertex sIndices
            GLint iTemp[3][3];
            memset(iTemp, 0, 36);

            //read the whole line to advance
            fgets(cLine, 256, fp);

            // be default add al attributes i.e v vt vn
            // if some have v or just v vt or v vn then the missing one will get default value
            // make an empty triangle
            Triangle triangle;
            // 1            
            triangle.vIndices[0]  = 0;
            triangle.vtIndices[0] = 0;
            triangle.vnIndices[0] = 0;
            // 2
            triangle.vIndices[1]  = 0;
            triangle.vtIndices[1] = 0;
            triangle.vnIndices[1] = 0;
            // 3
            triangle.vIndices[2]  = 0;
            triangle.vtIndices[2] = 0;
            triangle.vnIndices[2] = 0;

            // v vt vn
            if (m_bHasTexCoords && m_bHasNormals)
            {
                //extract the face info
				sscanf(cLine, " %i/%i/%i %i/%i/%i %i/%i/%i", &iTemp[0][0], &iTemp[1][0], &iTemp[2][0], 
															 &iTemp[0][1], &iTemp[1][1], &iTemp[2][1],
															 &iTemp[0][2], &iTemp[1][2], &iTemp[2][2]);
                // 1            
                triangle.vIndices[0]  = iTemp[0][0];
                triangle.vtIndices[0] = iTemp[1][0];
                triangle.vnIndices[0] = iTemp[2][0];
                // point 2
                triangle.vIndices[1]  = iTemp[0][1];
                triangle.vtIndices[1] = iTemp[1][1];
                triangle.vnIndices[1] = iTemp[2][1];
                // point 3
                triangle.vIndices[2]  = iTemp[0][2];
                triangle.vtIndices[2] = iTemp[1][2];
                triangle.vnIndices[2] = iTemp[2][2];
            }
			// v vt
			else if(m_bHasTexCoords && !m_bHasNormals)
			{
				sscanf(cLine, " %i/%i %i/%i %i/%i", &iTemp[0][0], &iTemp[1][0], 
													&iTemp[0][1], &iTemp[1][1], 
													&iTemp[0][2], &iTemp[1][2]);
				
                // 1            
                triangle.vIndices[0]  = iTemp[0][0];
                triangle.vtIndices[0] = iTemp[1][0];
                // 2
                triangle.vIndices[1]  = iTemp[0][1];
                triangle.vtIndices[1] = iTemp[1][1];
                // 3
                triangle.vIndices[2]  = iTemp[0][2];
                triangle.vtIndices[2] = iTemp[1][2];
			}
			// v vn - *need to see
			else if(!m_bHasTexCoords && m_bHasNormals)
			{
				sscanf(cLine, " %i//%i %i//%i %i//%i", &iTemp[0][0], &iTemp[2][0], 
													   &iTemp[0][1], &iTemp[2][1], 
													   &iTemp[0][2], &iTemp[2][2]);
                // 1            
                triangle.vIndices[0]  = iTemp[0][0];
                triangle.vnIndices[0] = iTemp[2][0];
                // 2
                triangle.vIndices[1]  = iTemp[0][1];
                triangle.vnIndices[1] = iTemp[2][1];
                // 3
                triangle.vIndices[2]  = iTemp[0][2];
                triangle.vnIndices[2] = iTemp[2][2];
			}
            //v
			else
			{
				sscanf(cLine, " %i %i %i", &iTemp[0][0], &iTemp[0][1], &iTemp[0][2]);
                
                // 1            
                triangle.vIndices[0]  = iTemp[0][0];

                // 2
                triangle.vIndices[1]  = iTemp[0][1];

                // 3
                triangle.vIndices[2]  = iTemp[0][2];
			}

            triangle.mMaterialIndex = currentMaterialIndex;

            // degug
            //fprintf(gpFile, "Current Material Index %d\n", triangle.mMaterialIndex);

            // done with triangle

            // add triangle to mTriangles vector
            mTriangles.push_back(triangle);

            unsigned int triangleIndex = mTriangles.size()-1;

            // add index of current triangle to current sub group
            mGroups.at(currentGroupIndex).subGroup.at(currentSubGroupIndex).triangles.push_back(triangleIndex);

            // debug
            //fprintf(gpFile, "%d\n", triangleIndex);
            //fprintf(gpFile, "%d\n", mTriangles.size());
        }
        // o: object group
        else if (iStart == 'o')
        {
            //read the whole line to advance
            fgets(cLine, 256, fp);

            // debug
            //fprintf(gpFile, "Group Name %s\n", cLine);

            // remove new line
            char *temp = strtok(cLine, " ");
            const char *iTemp = strtok(temp, "\n");

            // size > 1
            currentGroupIndex = AddGroup(iTemp);
            
            // every sub obj may or may not have all v vt vn
            // so need to check per object from start
            m_bHasTexCoords = false;
            m_bHasNormals   = false;
            m_bHasAtlasTexcoords = false;

            // debug
            //fprintf(gpFile, "current group : %d\n", currentGroupIndex);
            //fprintf(gpFile, "current material : %d\n", currentMaterialIndex);
            //fprintf(gpFile, "groups : %d\n", mGroups.size());
            //fprintf(gpFile, "stride %d\n",   mGroups.at(currentGroupIndex).stride);
        }
        // g: sub group / material group
        else if (iStart == 'g')
        {
            //read the whole line to advance
            fgets(cLine, 256, fp);

            // remove new line
            char *temp = strtok(cLine, " ");
            const char *iTemp = strtok(temp, "\n");

            // pass const char * as argument to string as parameter
            currentSubGroupIndex = AddSubGroup(iTemp, currentGroupIndex);

            mGroups.at(currentGroupIndex).subGroup.at(currentSubGroupIndex).stride = mTriangles.size()-1;

            // debug 
            //fprintf(gpFile, "Sub Group %s", cLine);
            //fprintf(gpFile, "Sub Group Index %d\n", currentSubGroupIndex);
            //fprintf(gpFile, "current group : %d\n", currentGroupIndex);

            //mGroups.at(currentGroupIndex).subGroup.at(currentSubGroupIndex).name = 
        }
        // usemtl : material name
        else if (iStart == 'u')
        {
            //read the whole line to advance
            fgets(cLine, 256, fp);
            
            char *temp = strtok(cLine, " ");
            temp = strtok(NULL, " ");
            char *iTemp = strtok(temp, "\n");
            
            // debug
            //fprintf(gpFile, "\tusemtl : %s\n", iTemp);

            // size > 1
            currentMaterialIndex = FindOrAddMaterial(iTemp);

            mGroups.at(currentGroupIndex).subGroup.at(currentSubGroupIndex).materialIndex = currentMaterialIndex;
            //mGroups.at(currentGroupIndex).subGroup.at(currentSubGroupIndex).stride = mTriangles.size()-1;

            // debug
            //fprintf(gpFile, "mat index : %d\n", currentMaterialIndex);
        }
        // mtllib
        else if (iStart == 'm')
        {
            //read the whole line to advance
            fgets(cLine, 256, fp);
        
            char *temp = strtok(cLine, " ");
            temp = strtok(NULL, " ");
            char *iTemp = strtok(temp, "\n");

            // mtlib : material library name
            //if(!tokens.at(0).compare("mtllib"))
            //{
                // size > 1
                mMtlLibName = iTemp;
                    
                // debug
                //fprintf(gpFile, "\tmtllib detected : %s\n", mMtlLibName.c_str());

                // data log
                fprintf(objlog, "mtllib detected : %s\n", mMtlLibName.c_str());

                ReadMTL(mMtlLibName);
            //} 
        }
        //skip
		else
		{
			//read the whole line to advance
			fgets(cLine, 256, fp);
		}
    }// tokens

    

    // data log
   
    fprintf(objlog, "Total Groups       : %d\n",   (GLuint)mGroups.size()-1); // group size minus default group
    fprintf(objlog, "Vertices           : %d\tTotal Vertices    (Vertices  * 3 x y z) : %d\n",  (GLuint)mVertices.size(),  (GLuint)mVertices.size()  * 3);
    fprintf(objlog, "Texcoords          : %d\tTotal Texcoords   (Texcoords * 2 u v)   : %d\n",  (GLuint)mTexcoords.size(), (GLuint)mTexcoords.size() * 2);
    fprintf(objlog, "Normals            : %d\tTotal Normals     (Normals   * 3 x y z) : %d\n",  (GLuint)mNormals.size(),   (GLuint)mNormals.size()   * 3);
    fprintf(objlog, "Total Triangles    : %d\tTotal Indices     (Total Triangles * 3) : %d\n",  (GLuint)mTriangles.size(), (GLuint)mTriangles.size() * 3);
    fprintf(objlog, "Total Materials    : %d\n", mMaterials.size());

    fprintf(objlog, "Note - All sizes are +1 than actual.\n");

    models[index].pGroups    = mGroups;
    models[index].pMaterials = mMaterials;
    models[index].pTextures  = mTextures;

    
    TotalTriangles += mTriangles.size();

    
    // compute bounding box
    //if (index == 0)
    computeAABB(index);
    

    // add atlas texcoordinates
    addAtlasTextureCoordinates(atlas_paths[index]);

    // NOTE - 
    // some materials from mtl file may have map_bump some may not
    // but if atleast one has we need tangents of a model
    // so for those materials there are no tangents we can add a flag or a default value for tangents in shader
    // the default tangents are used in IntersectionMipmpaTest shader
    if (m_bNeedTangents == true)
    {
        generateTangents();
        m_bHasTangents = true;
    }
    
    // debug
    //printLog();


    sortArrays();    

    prepareToRender(index, models);

    // debug
    //fprintf(gpFile, "\tExitting - LoadObj(std::string file, int index)\n");

    return true;
}



int LoadObjModels(GLuint maxobjects, Model *models, const char *paths[])
{
    // code

    // debug
    //fprintf(gpFile, "Entering - LoadObjModels(void)\n");

    // open the data obj log file
    objlog = fopen("objmodellog.txt", "w");
    if (objlog == NULL)
    {
        fprintf(gpFile, "\tCould Create/Open Obj Data Log File.Exitting Now...\n");
        return -1;
    }

    for (int i = 0; i < maxobjects; i++)
    LoadObj(paths[i], i, models);
    
    if (objlog)
    {
        fclose(objlog);
        objlog = 0;
    }
    

    // debug
    //fprintf(gpFile, "Exitting - LoadObjModels(void)\n");

    return 0;
}


GLuint createWhitePixelTexture(void)
{
    GLuint texture;
	GLfloat data[] = {1, 1, 1};
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_FLOAT, data);
	glBindTexture(GL_TEXTURE_2D, 0);

    return texture;
}

unsigned int getTriangleCount(void)
{
    // Has extra default triangle.
    // Hence returning one less.
    return mTriangles.size()-1;
}

void generateTangents(void)
{   
    // code

    vertex pVertex0;
    vertex pVertex1;
    vertex pVertex2;

    std::vector<vertex> m_vertexBuffer;

    int h = 0, j = 0, k = 0;

    unsigned int totalTriangles  = getTriangleCount();
    unsigned int totalVertices   = 0;

    float edge1[3]      = {0.0f, 0.0f, 0.0f};
    float edge2[3]      = {0.0f, 0.0f, 0.0f};
    float texEdge1[2]   = {0.0f, 0.0f};
    float texEdge2[2]   = {0.0f, 0.0f};
    float tangent[3]    = {0.0f, 0.0f, 0.0f};
    float bitangent[3]  = {0.0f, 0.0f, 0.0f};
    float det           = 0.0f;
    float nDotT         = 0.0f;
    float bDotB         = 0.0f;
    float length        = 0.0f;

    
    // calculate vertex tangents and bitangents
    for(unsigned int g = 0; g < mGroups.size(); g++)
    {
        Group currentGroup = mGroups.at(g);

        for (int j = 0; j < mGroups.at(g).subGroup.size(); j++)
        {
            for (int t = 0; t < currentGroup.subGroup.at(j).triangles.size(); t++)
            {

                Triangle triangle   = mTriangles.at(currentGroup.subGroup.at(j).triangles.at(t));


                unsigned int idx = 0;
         
                // point 1

                pVertex0.position[0]    = mVertices.at(triangle.vIndices[idx])[0];
                pVertex0.position[1]    = mVertices.at(triangle.vIndices[idx])[1];
                pVertex0.position[2]    = mVertices.at(triangle.vIndices[idx])[2];
 
                pVertex0.normal[0]      = mNormals.at(triangle.vnIndices[idx])[0];
                pVertex0.normal[1]      = mNormals.at(triangle.vnIndices[idx])[1];
                pVertex0.normal[2]      = mNormals.at(triangle.vnIndices[idx])[2];
   
                pVertex0.texCoord[0]    = mTexcoords.at(triangle.vtIndices[idx])[0];
                pVertex0.texCoord[1]    = mTexcoords.at(triangle.vtIndices[idx])[1];

                idx++;

                // point 1

                pVertex1.position[0]    = mVertices.at(triangle.vIndices[idx])[0];
                pVertex1.position[1]    = mVertices.at(triangle.vIndices[idx])[1];
                pVertex1.position[2]    = mVertices.at(triangle.vIndices[idx])[2];
    
                pVertex1.normal[0]      = mNormals.at(triangle.vnIndices[idx])[0];
                pVertex1.normal[1]      = mNormals.at(triangle.vnIndices[idx])[1];
                pVertex1.normal[2]      = mNormals.at(triangle.vnIndices[idx])[2];

                pVertex1.texCoord[0]    = mTexcoords.at(triangle.vtIndices[idx])[0];
                pVertex1.texCoord[1]    = mTexcoords.at(triangle.vtIndices[idx])[1];

                idx++;

                pVertex2.position[0]    = mVertices.at(triangle.vIndices[idx])[0];
                pVertex2.position[1]    = mVertices.at(triangle.vIndices[idx])[1];
                pVertex2.position[2]    = mVertices.at(triangle.vIndices[idx])[2];

                pVertex2.normal[0]      = mNormals.at(triangle.vnIndices[idx])[0];
                pVertex2.normal[1]      = mNormals.at(triangle.vnIndices[idx])[1];
                pVertex2.normal[2]      = mNormals.at(triangle.vnIndices[idx])[2];

                pVertex2.texCoord[0]    = mTexcoords.at(triangle.vtIndices[idx])[0];
                pVertex2.texCoord[1]    = mTexcoords.at(triangle.vtIndices[idx])[1];


                // calculate the triangle face tangent and bitangent
                edge1[0] = pVertex1.position[0] - pVertex0.position[0];
                edge1[1] = pVertex1.position[1] - pVertex0.position[1];
                edge1[2] = pVertex1.position[2] - pVertex0.position[2];

                edge2[0] = pVertex2.position[0] - pVertex0.position[0];
                edge2[1] = pVertex2.position[1] - pVertex0.position[1];
                edge2[2] = pVertex2.position[2] - pVertex0.position[2];

                texEdge1[0] = pVertex1.texCoord[0] - pVertex0.texCoord[0];
                texEdge1[1] = pVertex1.texCoord[1] - pVertex0.texCoord[1];

                texEdge2[0] = pVertex2.texCoord[0] - pVertex0.texCoord[0];
                texEdge2[1] = pVertex2.texCoord[1] - pVertex0.texCoord[1];

                det = texEdge1[0] * texEdge2[1] - texEdge2[0] * texEdge1[1];
                
                if (fabs(det) < 1e-6f)
                {
                    tangent[0] = 1.0f;
                    tangent[1] = 0.0f;
                    tangent[2] = 0.0f;

                    bitangent[0] = 0.0f;
                    bitangent[1] = 1.0f;
                    bitangent[2] = 0.0f;
                }
                else
                {
                    det = 1.0f / det;

                    tangent[0] = (texEdge2[1] * edge1[0] - texEdge1[1] * edge2[0]) * det;
                    tangent[1] = (texEdge2[1] * edge1[1] - texEdge1[1] * edge2[1]) * det;
                    tangent[2] = (texEdge2[1] * edge1[2] - texEdge1[1] * edge2[2]) * det;

                    bitangent[0] = (-texEdge2[0] * edge1[0] + texEdge1[0] * edge2[0]) * det;
                    bitangent[1] = (-texEdge2[0] * edge1[1] + texEdge1[0] * edge2[1]) * det;
                    bitangent[2] = (-texEdge2[0] * edge1[2] + texEdge1[0] * edge2[2]) * det;
                }

                // accumulate the tangents and bitangents.

                pVertex0.tangent[0] += tangent[0];
                pVertex0.tangent[1] += tangent[1];
                pVertex0.tangent[2] += tangent[2];
                pVertex0.bitangent[0] += bitangent[0];
                pVertex0.bitangent[1] += bitangent[1];
                pVertex0.bitangent[2] += bitangent[2];

                pVertex1.tangent[0] += tangent[0];
                pVertex1.tangent[1] += tangent[1];
                pVertex1.tangent[2] += tangent[2];
                pVertex1.bitangent[0] += bitangent[0];
                pVertex1.bitangent[1] += bitangent[1];
                pVertex1.bitangent[2] += bitangent[2];

                pVertex2.tangent[0] += tangent[0];
                pVertex2.tangent[1] += tangent[1];
                pVertex2.tangent[2] += tangent[2];
                pVertex2.bitangent[0] += bitangent[0];
                pVertex2.bitangent[1] += bitangent[1];
                pVertex2.bitangent[2] += bitangent[2];

                m_vertexBuffer.push_back(pVertex0);
                m_vertexBuffer.push_back(pVertex1);
                m_vertexBuffer.push_back(pVertex2);
            }
        }
    }

    // orthogonalize and normalize the vertex tangents
    for (int i = 0; i < m_vertexBuffer.size(); ++i)
    {
        pVertex0 = m_vertexBuffer[i];

        // Gram-Schmidt orthogonalize tangent with normal.
        nDotT = pVertex0.normal[0] * pVertex0.tangent[0] +
                pVertex0.normal[1] * pVertex0.tangent[1] +
                pVertex0.normal[2] * pVertex0.tangent[2];

        pVertex0.tangent[0] -= pVertex0.normal[0] * nDotT;
        pVertex0.tangent[1] -= pVertex0.normal[1] * nDotT;
        pVertex0.tangent[2] -= pVertex0.normal[2] * nDotT;

        // normalize the tangent.
        length = 1.0f / sqrtf(pVertex0.tangent[0] * pVertex0.tangent[0] +
                              pVertex0.tangent[1] * pVertex0.tangent[1] +
                              pVertex0.tangent[2] * pVertex0.tangent[2]);

        pVertex0.tangent[0] *= length;
        pVertex0.tangent[1] *= length;
        pVertex0.tangent[2] *= length;

        // Calculate the handedness of the local tangent space.
        // The bitangent vector is the cross product between the triangle face
        // normal vector and the calculated tangent vector. The resulting
        // bitangent vector should be the same as the bitangent vector
        // calculated from the set of linear equations above. If they point in
        // different directions then we need to invert the cross product
        // calculated bitangent vector. We store this scalar multiplier in the
        // tangent vector's 'w' component so that the correct bitangent vector
        // can be generated in the normal mapping shader's vertex shader.
        //
        // Normal maps have a left handed coordinate system with the origin
        // located at the top left of the normal map texture. The x coordinates
        // run horizontally from left to right. The y coordinates run
        // vertically from top to bottom. The z coordinates run out of the
        // normal map texture towards the viewer. Our handedness calculations
        // must take this fact into account as well so that the normal mapping
        // shader's vertex shader will generate the correct bitangent vectors.
        // Some normal map authoring tools such as Crazybump
        // (http://www.crazybump.com/) includes options to allow you to control
        // the orientation of the normal map normal's y-axis.

        bitangent[0] = (pVertex0.normal[1] * pVertex0.tangent[2]) - 
                       (pVertex0.normal[2] * pVertex0.tangent[1]);
        bitangent[1] = (pVertex0.normal[2] * pVertex0.tangent[0]) -
                       (pVertex0.normal[0] * pVertex0.tangent[2]);
        bitangent[2] = (pVertex0.normal[0] * pVertex0.tangent[1]) - 
                       (pVertex0.normal[1] * pVertex0.tangent[0]);

        bDotB = bitangent[0] * pVertex0.bitangent[0] + 
                bitangent[1] * pVertex0.bitangent[1] + 
                bitangent[2] * pVertex0.bitangent[2];
        
        pVertex0.tangent[3] = (bDotB < 0.0f) ? 1.0f : -1.0f;

        pVertex0.bitangent[0] = bitangent[0];
        pVertex0.bitangent[1] = bitangent[1];
        pVertex0.bitangent[2] = bitangent[2];

        // debug
        /*fprintf(objlog, "\n");
        fprintf(objlog, "X - %f\n", pVertex0.tangent[0]);
        fprintf(objlog, "Y - %f\n", pVertex0.tangent[1]);
        fprintf(objlog, "Z - %f\n", pVertex0.tangent[2]);
        fprintf(objlog, "W - %f\n", pVertex0.tangent[3]);
        fprintf(objlog, "\n");*/

        sTangents.push_back(pVertex0.tangent[0]);
        sTangents.push_back(pVertex0.tangent[1]);
        sTangents.push_back(pVertex0.tangent[2]);
        sTangents.push_back(pVertex0.tangent[3]);
    }

    // debug
    //fprintf(objlog, "Modified Vertex Buffer Size %d\n", m_vertexBuffer.size());
    //fprintf(objlog, "Total Tangents - %d\n", sTangents.size());
}

//-------------------------------------------------------
// Previous Version //
//-------------------------------------------------------
/*void generateTangents(void)
{
    // debug
    //fprintf(gpFile, "Entering - generateTangents()\n");

    float edge1[3]      = { 0.0f, 0.0f, 0.0f };
    float edge2[3]      = { 0.0f, 0.0f, 0.0f };

    float texEdge1[2]   = {0.0f, 0.0f};
    float texEdge2[2]   = {0.0f, 0.0f};

    vec3 tangent = {0.0f, 0.0f, 0.0f};

    std::vector<vmath::vec3> tempTangents;
    std::vector<vmath::vec3> vertices;
    std::vector<vmath::vec3> normals;

    float det = 0.0f;
    float length = 0.0f;
    float nDotT = 0.0f;
    
    vec3 vertex1;
    vec3 vertex2;
    vec3 vertex3;

    vec3 normal1;
    vec3 normal2;
    vec3 normal3;

    vec2 tex1;
    vec2 tex2;
    vec2 tex3;

 int k = 0;
    // iterate through all groups
    for(unsigned int g = 0; g < mGroups.size(); g++)
    {
        Group currentGroup = mGroups.at(g);

        //iterate through all sub groups
        for (int j = 0; j < mGroups.at(g).subGroup.size(); j++)
        {
            // iterate thorugh each triangle of the sub group
            for (int t = 0; t < currentGroup.subGroup.at(j).triangles.size(); t++)
            {

                Triangle triangle   = mTriangles.at(currentGroup.subGroup.at(j).triangles.at(t));

                // iterate through each coordinates of the triangle
                int idx = 0;
         
                // point 1
                // vertices
                vertex1[0] = mVertices.at(triangle.vIndices[idx])[0];
                vertex1[1] = mVertices.at(triangle.vIndices[idx])[1];
                vertex1[2] = mVertices.at(triangle.vIndices[idx])[2];
                vertices.push_back(vertex1);
                // normals  
                normal1[0] = mNormals.at(triangle.vnIndices[idx])[0];
                normal1[1] = mNormals.at(triangle.vnIndices[idx])[1];
                normal1[2] = mNormals.at(triangle.vnIndices[idx])[2];
                normals.push_back(normal1);
                // texcoords
                tex1[0] = mTexcoords.at(triangle.vtIndices[idx])[0];
                tex1[1] = mTexcoords.at(triangle.vtIndices[idx])[1];

                idx++;

                // point 1
                // vertices
                vertex2[0] = mVertices.at(triangle.vIndices[idx])[0];
                vertex2[1] = mVertices.at(triangle.vIndices[idx])[1];
                vertex2[2] = mVertices.at(triangle.vIndices[idx])[2];
                vertices.push_back(vertex2);
                // normals  
                normal2[0] = mNormals.at(triangle.vnIndices[idx])[0];
                normal2[1] = mNormals.at(triangle.vnIndices[idx])[1];
                normal2[2] = mNormals.at(triangle.vnIndices[idx])[2];
                normals.push_back(normal2);
                // texcoords
                tex2[0] = mTexcoords.at(triangle.vtIndices[idx])[0];
                tex2[1] = mTexcoords.at(triangle.vtIndices[idx])[1];

                idx++;

                // point 3
                // vertices
                vertex3[0] = mVertices.at(triangle.vIndices[idx])[0];
                vertex3[1] = mVertices.at(triangle.vIndices[idx])[1];
                vertex3[2] = mVertices.at(triangle.vIndices[idx])[2];
                vertices.push_back(vertex3);
                // normals  
                normal3[0] = mNormals.at(triangle.vnIndices[idx])[0];
                normal3[1] = mNormals.at(triangle.vnIndices[idx])[1];
                normal3[2] = mNormals.at(triangle.vnIndices[idx])[2];
                normals.push_back(normal3);
                // texcoords
                tex3[0] = mTexcoords.at(triangle.vtIndices[idx])[0];
                tex3[1] = mTexcoords.at(triangle.vtIndices[idx])[1];

                // calculate the triangle face tangent
                edge1[0]    = vertex2[0] - vertex1[0];
                edge1[1]    = vertex2[1] - vertex1[1];
                edge1[2]    = vertex2[2] - vertex1[2];

                edge2[0]    = vertex3[0] - vertex1[0];
                edge2[1]    = vertex3[1] - vertex1[1];
                edge2[2]    = vertex3[2] - vertex1[2];
                
                texEdge1[0] = tex2[0]    - tex1[0];
                texEdge1[1] = tex2[1]    - tex1[1];
            
                texEdge2[0] = tex3[0]    - tex1[0];
                texEdge2[1] = tex3[1]    - tex1[1];

                det = texEdge1[0] * texEdge2[1] - texEdge2[0] * texEdge1[1];
                
                if (fabs(det) < 1e-6f)
                {
                    tangent[0] = 1.0f;
                    tangent[1] = 0.0f;
                    tangent[2] = 0.0f;
                }
                else
                {
                    det = 1.0f / det;

                    tangent[0] = (texEdge2[1] * edge1[0] - texEdge1[1] * edge2[0]) * det;
                    tangent[1] = (texEdge2[1] * edge1[1] - texEdge1[1] * edge2[1]) * det;
                    tangent[2] = (texEdge2[1] * edge1[2] - texEdge1[1] * edge2[2]) * det;
                }

                tempTangents.push_back(tangent);
                tempTangents.push_back(tangent);
                tempTangents.push_back(tangent);
            }
        }
    }

    // debug
    fprintf(objlog, "Total Vertices              %d\n", mVertices.size());
    fprintf(objlog, "Total Sorted Vertices       %d\n", sVertices.size());
    fprintf(objlog, "Total Recalculated Vertices %d\n", vertices.size());
    
    for (int i = 0; i < vertices.size(); i++)
    {
        vec3 normal;
        normal[0]  = normals.at(i)[0];
        normal[1]  = normals.at(i)[1];
        normal[2]  = normals.at(i)[2];
        
        vec3 tangent;
        tangent[0] = tempTangents.at(i)[0];
        tangent[1] = tempTangents.at(i)[1];
        tangent[2] = tempTangents.at(i)[2];

        nDotT = normal[0] * tangent[0] +
                normal[1] * tangent[1] +
                normal[2] * tangent[2];
        
        tangent[0] -= normal[0] * nDotT;
        tangent[1] -= normal[1] * nDotT;
        tangent[2] -= normal[2] * nDotT;

        length = 1.0f / sqrtf(tangent[0] * tangent[0] + 
                              tangent[1] * tangent[1] +
                              tangent[2] * tangent[2] );
        
        tangent[0] *= length;
        tangent[1] *= length;
        tangent[2] *= length;
        
        sTangents.push_back(tangent[0]);
        sTangents.push_back(tangent[1]);
        sTangents.push_back(tangent[2]);
        
        // debug
        fprintf(objlog, "\n");
        fprintf(objlog, "X - %f\n", tangent[0]);
        fprintf(objlog, "Y - %f\n", tangent[1]);
        fprintf(objlog, "Z - %f\n", tangent[2]);
        fprintf(objlog, "\n");
    }

    fprintf(objlog, "Total Tangents  - %d\n", sTangents.size());

    // debug
    //fprintf(gpFile, "Entering - generateTangents()\n");
}*/
//-------------------------------------------------------

void prepareToRender(int index, Model *models)
{   
    // code
    
    void cleanUp(void);

    // create Vao //
    glGenVertexArrays(1, &models[index].vao_model);
    glBindVertexArray(models[index].vao_model);
    // position
    glGenBuffers(1, &models[index].vbo_model_position);
    glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_model_position);
    glBufferData(GL_ARRAY_BUFFER, sVertices.size() * sizeof(GLfloat), (const void*)&sVertices[0], GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &models[index].vbo_model_color);
    glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_model_color);
    glBufferData(GL_ARRAY_BUFFER, sMaterials.size() * sizeof(GLfloat), (const void*)&sMaterials[0], GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLORS, 4, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLORS);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    // normal
    if (m_bHasNormals)
    {
        glGenBuffers(1, &models[index].vbo_model_normal);
        glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_model_normal);
        glBufferData(GL_ARRAY_BUFFER, sNormals.size() * sizeof(GLfloat), (const void*)&sNormals[0], GL_STATIC_DRAW);
        glVertexAttribPointer(AMC_ATTRIBUTE_NORMALS, 3, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMALS);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // tangent
    if (m_bHasTangents)
    {
        glGenBuffers(1, &models[index].vbo_model_tangent);
        glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_model_tangent);
        glBufferData(GL_ARRAY_BUFFER, sTangents.size() * sizeof(GLfloat), (const void*)&sTangents[0], GL_STATIC_DRAW);
        glVertexAttribPointer(AMC_ATTRIBUTE_TANGENTS, 4, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(AMC_ATTRIBUTE_TANGENTS);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // texture
    if (m_bHasTexCoords)
    {
        glGenBuffers(1, &models[index].vbo_model_texture);
        glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_model_texture);
        glBufferData(GL_ARRAY_BUFFER, sTexcoords.size() * sizeof(GLfloat), (const void*)&sTexcoords[0], GL_STATIC_DRAW);
        glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // atlas texture
    if (m_bHasAtlasTexcoords)
    {
        glGenBuffers(1, &models[index].vbo_model_atlas_texture);
        glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_model_atlas_texture);
        glBufferData(GL_ARRAY_BUFFER, sAtlasTexcoords.size() * sizeof(GLfloat), (const void*)&sAtlasTexcoords[0], GL_STATIC_DRAW);
        glVertexAttribPointer(AMC_ATTRIBUTE_ATLAS_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
        glEnableVertexAttribArray(AMC_ATTRIBUTE_ATLAS_TEXCOORD);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // indices
    glGenBuffers(1, &models[index].vbo_model_element);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[index].vbo_model_element);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sIndices.size() * sizeof(GLuint), (const void *)&sIndices[0], GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glBindVertexArray(0);

    cleanUp();
}


void cleanUp(void)
{

    mGroups.clear();
    mMaterials.clear();
    mVertices.clear();
    mNormals.clear();
    mTexcoords.clear();
    mTriangles.clear();
    mTextures.clear();
    mAtlasTexCoords.clear();
    
    // sorted overhead
    sVertices.clear();
    sNormals.clear();
    sTexcoords.clear();
    sIndices.clear();
    //sTangents.clear();
    sAtlasTexcoords.clear();
}

void RenderObject(int index, Model models[])
{
	glBindVertexArray(models[index].vao_model);
	
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[index].vbo_model_element);
	
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    // for each group
    for(unsigned int g = 0; g < models[index].pGroups.size(); g++)
    {
        Group currentGroup = models[index].pGroups.at(g);
        Material currentMaterial = models[index].pMaterials.at(0); // default material

        // for each sub group
        for (unsigned int j = 0; j < currentGroup.subGroup.size(); j++)
        {
 
            currentMaterial     = mMaterials.at(currentGroup.subGroup.at(j).materialIndex);

            if(currentMaterial.has_map_Kd)
            glBindTexture(GL_TEXTURE_2D, models[index].pTextures.at(currentMaterial.index_map_Kd).id);        

            glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(j).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(j).stride * 3 * sizeof(GLuint))));
        }
    }
    
    //glDrawElements(GL_TRIANGLES, sIndices.size(), GL_UNSIGNED_INT, 0);
	
    glBindVertexArray(0);
}

/*
void RenderObject(int index)
{
	glBindVertexArray(models[index].vao_model);
	
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[index].vbo_model_element);

	// for each group
    for(unsigned int g = 0; g < models[index].pGroups.size(); g++)
    {
        Group currentGroup = models[index].pGroups.at(g);
        Material currentMaterial = models[index].pMaterials.at(0); // default material
		
        // for each sub group
        for (unsigned int i = 0; i < currentGroup.subGroup.size(); i++)
		{
			currentMaterial = models[index].pMaterials.at(currentGroup.subGroup.at(i).materialIndex);
																	
			glActiveTexture(GL_TEXTURE1);
            if(currentMaterial.has_map_Kd) glBindTexture(GL_TEXTURE_2D, models[index].pTextures.at(currentMaterial.index_map_Kd).id);
            else glBindTexture(GL_TEXTURE_2D, createWhitePixelTexture());

            glActiveTexture(GL_TEXTURE2);
            if (currentMaterial.has_map_bump) glBindTexture(GL_TEXTURE_2D, models[index].pTextures.at(currentMaterial.index_map_bump).id);
            
			// draw
			glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(i).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(i).stride) * 3 * sizeof(GLuint)));
		}
    }

	glBindVertexArray(0);
}
*/

void sortArrays(void)
{
    int k = 0;
    // iterate through all groups
    for(unsigned int g = 0; g < mGroups.size(); g++)
    {
        Group currentGroup = mGroups.at(g);
        Material currentMaterial = mMaterials.at(0); // defualt
        
        //iterate through all sub groups
        for (int j = 0; j < mGroups.at(g).subGroup.size(); j++)
        {
            // iterate thorugh each triangle of the sub group
            for (int t = 0; t < currentGroup.subGroup.at(j).triangles.size(); t++)
            {
                currentMaterial     = mMaterials.at(currentGroup.subGroup.at(j).materialIndex);

                Triangle triangle   = mTriangles.at(currentGroup.subGroup.at(j).triangles.at(t));

                // iterate through each coordinate of the triangle
                for (int idx = 0; idx <= 2; idx++)
                {
                    sMaterials.push_back(currentMaterial.diffuse[0]);   // R
                    sMaterials.push_back(currentMaterial.diffuse[1]);   // G
                    sMaterials.push_back(currentMaterial.diffuse[2]);   // B
                    sMaterials.push_back(1.0f);                         // A           

                    // vertices
                    sVertices.push_back(mVertices.at(triangle.vIndices[idx])[0]);
                    sVertices.push_back(mVertices.at(triangle.vIndices[idx])[1]);
                    sVertices.push_back(mVertices.at(triangle.vIndices[idx])[2]);
                        
                    // indices
                    sIndices.push_back(k++);

                    // texcoords
                    sTexcoords.push_back(mTexcoords.at(triangle.vtIndices[idx])[0]);
                    sTexcoords.push_back(mTexcoords.at(triangle.vtIndices[idx])[1]);

                    // atlas texcoords
                    sAtlasTexcoords.push_back(mAtlasTexCoords.at(triangle.vatIndices[idx])[0]);
                    sAtlasTexcoords.push_back(mAtlasTexCoords.at(triangle.vatIndices[idx])[1]);

                    // normals
                    sNormals.push_back(mNormals.at(triangle.vnIndices[idx])[0]);
                    sNormals.push_back(mNormals.at(triangle.vnIndices[idx])[1]);
                    sNormals.push_back(mNormals.at(triangle.vnIndices[idx])[2]);

                    // fprintf(gpFile, " %f\n", (mNormals.at(triangle.vnIndices[idx])[0]));
                    // fprintf(gpFile, " %f\n", (mNormals.at(triangle.vnIndices[idx])[1]));
                    // fprintf(gpFile, " %f\n", (mNormals.at(triangle.vnIndices[idx])[2]));
                }
            }
        }
    }

    // debug
    //fprintf(gpFile, "sorted vertices size %d\n", sVertices.size());
    // fprintf(gpFile, "sorted normals size %d\n", sNormals.size());

    // for (int i = 0, j = 0; i < sNormals.size(); i++)
    // {
    //    fprintf(gpFile, " %f\n",sNormals.at(i));
    // }

   //fprintf(gpFile, "Indices size %d\n", sIndices.size());
}


void printLog()
{
    fprintf(objlog, "-------------------------------------------\n");
    // skip default group
    for(unsigned int g = 0; g < mGroups.size(); g++)
    {
        Group currentGroup = mGroups.at(g);
        
        fprintf(objlog, "\n");
        fprintf(objlog, "\tGroup Index          : %d\n", g);
        fprintf(objlog, "\tGroup Name           : %s\n", currentGroup.name.c_str());
        fprintf(objlog, "\tTotal Sub Groups     : %d\n", (int)currentGroup.subGroup.size());
        fprintf(objlog, "\tHas Texcoords        : %d\n", m_bHasTexCoords ?      1 : 0);
        fprintf(objlog, "\tHas Normals          : %d\n", m_bHasNormals ?        1 : 0);
        fprintf(objlog, "\tHas AtlasTexcoords   : %d\n", m_bHasAtlasTexcoords ? 1 : 0);
        fprintf(objlog, "\tHas Tangents         : %d\n", m_bHasTangents ?       1 : 0);

        fprintf(objlog, "\n");
        
        Material currentMaterial = mMaterials.at(0);

        for (unsigned int i = 0; i < currentGroup.subGroup.size(); i++)
        {
            fprintf(objlog, "\tSub Group-----------------------\n");
            fprintf(objlog, "\tIndex            : %d\n", i);
            fprintf(objlog, "\tName             : %s\n", currentGroup.subGroup.at(i).name.c_str());
            fprintf(objlog, "\tMaterial Index   : %d\n", (GLint)currentGroup.subGroup.at(i).materialIndex);
            fprintf(objlog, "\tTriangles        : %d\n", (GLint)currentGroup.subGroup.at(i).triangles.size());
            fprintf(objlog, "\tStride           : %d\n", currentGroup.subGroup.at(i).stride);

            currentMaterial = mMaterials.at(currentGroup.subGroup.at(i).materialIndex);

            fprintf(objlog, "\tusemtl           : %s\n", currentMaterial.name.c_str());
            fprintf(objlog, "\tHas map Kd       : %d\n", (GLint)(currentMaterial.has_map_Kd) ? 1 : 0);
            fprintf(objlog, "\tHas map Ks       : %d\n", (GLint)(currentMaterial.has_map_Ks) ? 1 : 0);
            fprintf(objlog, "\tHas map bump     : %d\n", (GLint)(currentMaterial.has_map_bump) ? 1 : 0);
            fprintf(objlog, "\n");
        }

        fprintf(objlog, "\t--------------------------------\n");
    }
    fprintf(objlog, "-------------------------------------------\n");
}


Model getModel(GLint index)
{
    return models[index];
}

void deleteObjects(void)
{
	// delete obj models
	for (int i = 0; i < MAX_OBJECTS; i++)
	{
		if (models[i].vao_model)
		{
			glDeleteVertexArrays(1, &models[i].vao_model);
			models[i].vao_model = 0;
		}

		if (models[i].vbo_model_position)
		{
			glDeleteBuffers(1, &models[i].vbo_model_position);
			models[i].vbo_model_position = 0;
		}

		if (models[i].vbo_model_normal)
		{
			glDeleteBuffers(1, &models[i].vbo_model_normal);
			models[i].vbo_model_normal = 0;
		}

		if (models[i].vbo_model_texture)
		{
			glDeleteBuffers(1, &models[i].vbo_model_texture);
			models[i].vbo_model_texture = 0;
		}

		if (models[i].vbo_model_element);
		{
			glDeleteBuffers(1, &models[i].vbo_model_element);
			models[i].vbo_model_element = 0;
		}

        if (models[i].vao_aabb)
        {
            glDeleteVertexArrays(1, &models[i].vao_aabb);
            models[i].vao_aabb = 0;
        }

        if (models[i].vbo_position_aabb)
        {
            glDeleteBuffers(1, &models[i].vbo_position_aabb);
            models[i].vbo_position_aabb = 0;
        }

		//delete textures
		for(unsigned int i = 0; i < models[i].pTextures.size(); i++)
		{
			if(glIsTexture(models[i].pTextures.at(i).id))
			glDeleteTextures(1, &models[i].pTextures.at(i).id);
			models[i].pTextures.at(i).id = 0;
		}
		models[i].pTextures.clear();
		models[i].pGroups.clear();
		models[i].pMaterials.clear();
	}
}
