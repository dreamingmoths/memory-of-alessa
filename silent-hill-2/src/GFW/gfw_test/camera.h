#ifndef CAMERA_H
#define CAMERA_H

void SetVu0ViewScreenClipMatrix(sceVu0FMATRIX view_screen, sceVu0FMATRIX view_clip, sceVu0FMATRIX clip_screen, sceVu0FVECTOR clip_vol, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);

#endif // CAMERA_H
