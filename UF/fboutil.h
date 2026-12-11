/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


GLenum buffers01[]  = {GL_COLOR_ATTACHMENT0,
                                GL_COLOR_ATTACHMENT1};

GLenum buffers12[]  = {GL_COLOR_ATTACHMENT1,
                                GL_COLOR_ATTACHMENT2};

GLenum buffers13[]  = {GL_COLOR_ATTACHMENT1,
                                GL_COLOR_ATTACHMENT3};

GLenum buffers04[]  = {GL_COLOR_ATTACHMENT0,
                                GL_COLOR_ATTACHMENT4};

GLenum buffers14[]  = {GL_COLOR_ATTACHMENT1,
                                GL_COLOR_ATTACHMENT4};

GLenum buffers23[]  = {GL_COLOR_ATTACHMENT2,
                                GL_COLOR_ATTACHMENT3};

GLenum buffers34[]  = {GL_COLOR_ATTACHMENT3,
                                GL_COLOR_ATTACHMENT4};

GLenum buffers56[]  = {GL_COLOR_ATTACHMENT5,
                                GL_COLOR_ATTACHMENT6};

GLenum buffers012[] = {GL_COLOR_ATTACHMENT0,
                                GL_COLOR_ATTACHMENT1,
                                GL_COLOR_ATTACHMENT2};

GLenum buffers567[] = {GL_COLOR_ATTACHMENT5,
                                GL_COLOR_ATTACHMENT6,
                                GL_COLOR_ATTACHMENT7};


GLenum buffers123[] = {GL_COLOR_ATTACHMENT1, 
                                GL_COLOR_ATTACHMENT2,
                                GL_COLOR_ATTACHMENT3}; 

GLenum buffers134[] = {GL_COLOR_ATTACHMENT1, 
                                GL_COLOR_ATTACHMENT3,
                                GL_COLOR_ATTACHMENT4}; 

GLenum buffers0123[] = {GL_COLOR_ATTACHMENT0,
                                 GL_COLOR_ATTACHMENT1,
                                 GL_COLOR_ATTACHMENT2,
                                 GL_COLOR_ATTACHMENT3};
GLenum buffers0125[] = {GL_COLOR_ATTACHMENT0,
                                 GL_COLOR_ATTACHMENT1,
                                 GL_COLOR_ATTACHMENT2,
                                 GL_COLOR_ATTACHMENT5};

GLenum buffers01234[] = {GL_COLOR_ATTACHMENT0,
                                   GL_COLOR_ATTACHMENT1,
                                   GL_COLOR_ATTACHMENT2,
                                   GL_COLOR_ATTACHMENT3,
                                   GL_COLOR_ATTACHMENT4};

GLenum buffers012345[] = {GL_COLOR_ATTACHMENT0,
                                   GL_COLOR_ATTACHMENT1,
                                   GL_COLOR_ATTACHMENT2,
                                   GL_COLOR_ATTACHMENT3,
                                   GL_COLOR_ATTACHMENT4,
                                   GL_COLOR_ATTACHMENT5};



GLenum buffersAll[]  = {GL_COLOR_ATTACHMENT0,
                                 GL_COLOR_ATTACHMENT1,
                                 GL_COLOR_ATTACHMENT2,
                                 GL_COLOR_ATTACHMENT3,
                                 GL_COLOR_ATTACHMENT4,
                                 GL_COLOR_ATTACHMENT5,
                                 GL_COLOR_ATTACHMENT6,
                                 GL_COLOR_ATTACHMENT7};
