/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



std::map<std::string, GLuint> mTextureIDs;

GLuint texturePoolGet(std::string name)
{
    GLuint textureID = 0;
    std::map<std::string, GLuint>::iterator textureIDsIterator;
    textureIDsIterator = mTextureIDs.find(name);

    if (textureIDsIterator != mTextureIDs.end())
    {
        textureID = textureIDsIterator->second;
    }
    else
    {
        // debug
        //fprintf(gpFile, "TexturePool GetTexture Did not find texture with name\t%s.\n", name.c_str());
    }

    return textureID;
}


bool texturePoolAdd(std::string name, GLuint textureID)
{
    //fprintf(gpFile, "Entering texturePoolAdd()\n");

    std::map<std::string, GLuint>::iterator textureIDsIterator = mTextureIDs.find(name);

    // found name
    if (textureIDsIterator != mTextureIDs.end())
    {
        GLuint id = textureIDsIterator->second;
        if (id == textureID)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    // name not found : insert
    else
    {
        mTextureIDs[name] = textureID;
        return true;
    }

    //fprintf(gpFile, "Exitting texturePoolAdd()\n");
}


void texturePoolDelete(std::string name)
{
    std::map<std::string, GLuint>::iterator it = mTextureIDs.find(name);
    if (it != mTextureIDs.end())
    {
        if (glIsTexture(it->second))
        glDeleteTextures(1, &(it->second));
        mTextureIDs.erase(it); // erasing by iterator
    }
    else
    {
        //fprintf(gpFile, "Texture Pool Delete Texture : NOTE: A texture with this name does not exit.");
    }
}
