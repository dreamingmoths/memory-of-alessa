#ifndef SH2GFW_GLOBALDEF_H
#define SH2GFW_GLOBALDEF_H

#define FOGPARAM(_i) Env_ctl.fogparm.fl32[_i]
#define FOGFAR       FOGPARAM(0)
#define FOGNEAR      FOGPARAM(1)
#define FOGMAX       FOGPARAM(2)
#define FOGMIN       FOGPARAM(3)

extern Q_WORDDATA CalcTex_buffer[2304];

#endif // SH2GFW_GLOBALDEF_H
