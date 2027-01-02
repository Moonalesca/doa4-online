The upscaling program of DOA4 Online
====================================

This folder holds realesrgan-ncnn-vulkan and its model realesrgan-x4plus, unchanged, from the official release v0.2.5.0
of Real-ESRGAN (https://github.com/xinntao/Real-ESRGAN/releases/tag/v0.2.5.0), file
realesrgan-ncnn-vulkan-20220424-windows.zip or realesrgan-ncnn-vulkan-20220424-ubuntu.zip. The other models and the sample
pictures of that file are left out. DOA4 Online runs the program to enlarge the textures of the DOA2U stages.

What is in it, and the licence of each part. Every text is a word for word copy from the place named.

Real-ESRGAN.txt                BSD 3-Clause. The model (models/realesrgan-x4plus.param and .bin), by Xintao Wang and others.
                               https://github.com/xinntao/Real-ESRGAN, LICENSE at tag v0.2.5.0
Real-ESRGAN-ncnn-vulkan.txt    MIT. The program, by Xintao Wang, based on realsr-ncnn-vulkan by nihui.
                               https://github.com/xinntao/Real-ESRGAN-ncnn-vulkan, LICENSE at tag v0.2.0

Built into the program, at the versions its source names:

ncnn.txt                       BSD 3-Clause, with parts under the zlib and BSD 2-Clause licences. By Tencent.
                               https://github.com/Tencent/ncnn, LICENSE.txt at 6125c9f47cd14b589de0521350668cf9d3d37e3c
glslang.txt                    BSD 3-Clause and the other licences the text names. By The Khronos Group and others.
                               https://github.com/KhronosGroup/glslang, LICENSE.txt at 4afd69177258d0636f78d2c4efb823ab6382a187
libwebp.txt                    BSD 3-Clause. By Google.
libwebp-patents.txt            Its patent grant.
                               https://github.com/webmproject/libwebp, COPYING and PATENTS at
                               8ea81561d2fdd382da60f57958741a7c23a18eb6
stb.txt                        MIT or public domain. stb_image and stb_image_write by Sean Barrett (Linux program).
                               https://github.com/nothings/stb, from the end of stb_image.h 2.26
dirent.txt                     MIT. By Toni Ronkko (Windows program).
                               https://github.com/tronkko/dirent, LICENSE at ee812d43cff8d3aeab3b0200298954b782eb1c47

Without a text of its own here:

vcomp140.dll (Windows)         Microsoft's OpenMP runtime, a redistributable file under Microsoft's terms for its Visual C++
                               redistributable package. The Windows program also has Microsoft's C and C++ runtime built in.
GCC's C++ library (Linux)      Built into the Linux program by its makers. GPL version 3 with the GCC Runtime Library
                               Exception, which lets a program built with GCC be passed on under its own terms.
