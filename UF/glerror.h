/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


using std::stringstream;

std::string checkFramebufferStatus()
{
    // debug
    //fprintf(gpFile, "Entering checkFramebufferStatus()\n");


    switch(glCheckFramebufferStatus(GL_FRAMEBUFFER))
    {
        case GL_FRAMEBUFFER_COMPLETE:
            return "okay";
        
        case GL_FRAMEBUFFER_UNSUPPORTED:
            return "Setup FBO failed. Unsupported framebuffer format.";

        case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
            return "Setup FBO failed. Missing attachment.";
        
        case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
            return "Setup FBO failed. Incomplete attachment.";
        
        //case GL_FRAMEBUFFER_INCOMPLETE_DIMENSIONS:
            //return "Setup FBO failed. Attached images must have the same dimensions.";
        
        //case GL_FRAMEBUFFER_IMCOMPLETE_FORMATS:
            //return "Setup FBO failed. Attached images must have the same format.";

        case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
            return "Setup FBO failed. Missing draw buffer.";
        
        case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
            return "Setup FBO failed. Missing read buffer.";
        
        case GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE:
            return "Setup FBO failed. Attached images must have the same number of samples.";
        
        case GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS:
            return "Setup FBO failed. Incomplete layer targets.";

        //case GL_FRAMEBUFFER_INCOMPLETE_LAYER_COUNT:
            //return "Setup FBO failed. Incomplete layer count.";

        default:
            {
                stringstream str;
                str << "Setup FBO failed. Fatal error.";
                str << std::hex << (glCheckFramebufferStatus(GL_FRAMEBUFFER)); 
                return str.str();
            }
    }

    // debug
    //fprintf(gpFile, "Exitting checkFramebufferStatus()\n");
}
