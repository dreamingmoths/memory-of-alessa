# This is a generated file! Please edit source .ksy file and use kaitai-struct-compiler to rebuild
# type: ignore

import kaitaistruct
from kaitaistruct import KaitaiStruct, KaitaiStream, BytesIO


if getattr(kaitaistruct, 'API_VERSION', (0, 9)) < (0, 11):
    raise Exception("Incompatible Kaitai Struct Python API: 0.11 or later is required, but you have %s" % (kaitaistruct.__version__))

class Sh3(KaitaiStruct):
    def __init__(self, _io, _parent=None, _root=None):
        super(Sh3, self).__init__(_io)
        self._parent = _parent
        self._root = _root or self
        self._read()

    def _read(self):
        pass


    def _fetch_instances(self):
        pass

    class IVector4(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(Sh3.IVector4, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.x = self._io.read_s4le()
            self.y = self._io.read_s4le()
            self.z = self._io.read_s4le()
            self.w = self._io.read_s4le()


        def _fetch_instances(self):
            pass


    class Matrix4(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(Sh3.Matrix4, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.d = []
            for i in range(16):
                self.d.append(self._io.read_f4le())



        def _fetch_instances(self):
            pass
            for i in range(len(self.d)):
                pass



    class Q(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(Sh3.Q, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self._unnamed0 = self._io.read_bytes(16)


        def _fetch_instances(self):
            pass
            _ = self.fv
            if hasattr(self, '_m_fv'):
                pass
                for i in range(len(self._m_fv)):
                    pass


            _ = self.iv
            if hasattr(self, '_m_iv'):
                pass
                for i in range(len(self._m_iv)):
                    pass


            _ = self.q
            if hasattr(self, '_m_q'):
                pass
                for i in range(len(self._m_q)):
                    pass


            _ = self.s16
            if hasattr(self, '_m_s16'):
                pass
                for i in range(len(self._m_s16)):
                    pass


            _ = self.s32
            if hasattr(self, '_m_s32'):
                pass
                for i in range(len(self._m_s32)):
                    pass


            _ = self.s64
            if hasattr(self, '_m_s64'):
                pass
                for i in range(len(self._m_s64)):
                    pass


            _ = self.s8
            if hasattr(self, '_m_s8'):
                pass
                for i in range(len(self._m_s8)):
                    pass


            _ = self.u128
            if hasattr(self, '_m_u128'):
                pass
                self._m_u128._fetch_instances()

            _ = self.u16
            if hasattr(self, '_m_u16'):
                pass
                for i in range(len(self._m_u16)):
                    pass


            _ = self.u32
            if hasattr(self, '_m_u32'):
                pass
                for i in range(len(self._m_u32)):
                    pass


            _ = self.u64
            if hasattr(self, '_m_u64'):
                pass
                for i in range(len(self._m_u64)):
                    pass


            _ = self.u8
            if hasattr(self, '_m_u8'):
                pass
                for i in range(len(self._m_u8)):
                    pass



        @property
        def fv(self):
            if hasattr(self, '_m_fv'):
                return self._m_fv

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_fv = []
            for i in range(4):
                self._m_fv.append(self._io.read_f4le())

            self._io.seek(_pos)
            return getattr(self, '_m_fv', None)

        @property
        def iv(self):
            if hasattr(self, '_m_iv'):
                return self._m_iv

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_iv = []
            for i in range(4):
                self._m_iv.append(self._io.read_s4le())

            self._io.seek(_pos)
            return getattr(self, '_m_iv', None)

        @property
        def q(self):
            if hasattr(self, '_m_q'):
                return self._m_q

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_q = []
            for i in range(4):
                self._m_q.append(self._io.read_s4le())

            self._io.seek(_pos)
            return getattr(self, '_m_q', None)

        @property
        def s16(self):
            if hasattr(self, '_m_s16'):
                return self._m_s16

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_s16 = []
            for i in range(8):
                self._m_s16.append(self._io.read_s2le())

            self._io.seek(_pos)
            return getattr(self, '_m_s16', None)

        @property
        def s32(self):
            if hasattr(self, '_m_s32'):
                return self._m_s32

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_s32 = []
            for i in range(4):
                self._m_s32.append(self._io.read_s4le())

            self._io.seek(_pos)
            return getattr(self, '_m_s32', None)

        @property
        def s64(self):
            if hasattr(self, '_m_s64'):
                return self._m_s64

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_s64 = []
            for i in range(2):
                self._m_s64.append(self._io.read_s8le())

            self._io.seek(_pos)
            return getattr(self, '_m_s64', None)

        @property
        def s8(self):
            if hasattr(self, '_m_s8'):
                return self._m_s8

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_s8 = []
            for i in range(16):
                self._m_s8.append(self._io.read_s1())

            self._io.seek(_pos)
            return getattr(self, '_m_s8', None)

        @property
        def u128(self):
            if hasattr(self, '_m_u128'):
                return self._m_u128

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_u128 = Sh3.U16(self._io, self, self._root)
            self._io.seek(_pos)
            return getattr(self, '_m_u128', None)

        @property
        def u16(self):
            if hasattr(self, '_m_u16'):
                return self._m_u16

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_u16 = []
            for i in range(8):
                self._m_u16.append(self._io.read_u2le())

            self._io.seek(_pos)
            return getattr(self, '_m_u16', None)

        @property
        def u32(self):
            if hasattr(self, '_m_u32'):
                return self._m_u32

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_u32 = []
            for i in range(4):
                self._m_u32.append(self._io.read_u4le())

            self._io.seek(_pos)
            return getattr(self, '_m_u32', None)

        @property
        def u64(self):
            if hasattr(self, '_m_u64'):
                return self._m_u64

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_u64 = []
            for i in range(2):
                self._m_u64.append(self._io.read_u8le())

            self._io.seek(_pos)
            return getattr(self, '_m_u64', None)

        @property
        def u8(self):
            if hasattr(self, '_m_u8'):
                return self._m_u8

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_u8 = []
            for i in range(16):
                self._m_u8.append(self._io.read_u1())

            self._io.seek(_pos)
            return getattr(self, '_m_u8', None)


    class QWorddata(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(Sh3.QWorddata, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self._unnamed0 = self._io.read_bytes(16)


        def _fetch_instances(self):
            pass
            _ = self.fl32
            if hasattr(self, '_m_fl32'):
                pass
                for i in range(len(self._m_fl32)):
                    pass


            _ = self.sc8
            if hasattr(self, '_m_sc8'):
                pass
                for i in range(len(self._m_sc8)):
                    pass


            _ = self.si32
            if hasattr(self, '_m_si32'):
                pass
                for i in range(len(self._m_si32)):
                    pass


            _ = self.ss16
            if hasattr(self, '_m_ss16'):
                pass
                for i in range(len(self._m_ss16)):
                    pass


            _ = self.uc8
            if hasattr(self, '_m_uc8'):
                pass
                for i in range(len(self._m_uc8)):
                    pass


            _ = self.ui32
            if hasattr(self, '_m_ui32'):
                pass
                for i in range(len(self._m_ui32)):
                    pass


            _ = self.ul128
            if hasattr(self, '_m_ul128'):
                pass
                self._m_ul128._fetch_instances()

            _ = self.ul64
            if hasattr(self, '_m_ul64'):
                pass
                for i in range(len(self._m_ul64)):
                    pass


            _ = self.us16
            if hasattr(self, '_m_us16'):
                pass
                for i in range(len(self._m_us16)):
                    pass



        @property
        def fl32(self):
            if hasattr(self, '_m_fl32'):
                return self._m_fl32

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_fl32 = []
            for i in range(4):
                self._m_fl32.append(self._io.read_f4le())

            self._io.seek(_pos)
            return getattr(self, '_m_fl32', None)

        @property
        def sc8(self):
            if hasattr(self, '_m_sc8'):
                return self._m_sc8

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_sc8 = []
            for i in range(16):
                self._m_sc8.append(self._io.read_s1())

            self._io.seek(_pos)
            return getattr(self, '_m_sc8', None)

        @property
        def si32(self):
            if hasattr(self, '_m_si32'):
                return self._m_si32

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_si32 = []
            for i in range(4):
                self._m_si32.append(self._io.read_s4le())

            self._io.seek(_pos)
            return getattr(self, '_m_si32', None)

        @property
        def ss16(self):
            if hasattr(self, '_m_ss16'):
                return self._m_ss16

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_ss16 = []
            for i in range(8):
                self._m_ss16.append(self._io.read_s2le())

            self._io.seek(_pos)
            return getattr(self, '_m_ss16', None)

        @property
        def uc8(self):
            if hasattr(self, '_m_uc8'):
                return self._m_uc8

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_uc8 = []
            for i in range(16):
                self._m_uc8.append(self._io.read_u1())

            self._io.seek(_pos)
            return getattr(self, '_m_uc8', None)

        @property
        def ui32(self):
            if hasattr(self, '_m_ui32'):
                return self._m_ui32

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_ui32 = []
            for i in range(4):
                self._m_ui32.append(self._io.read_u4le())

            self._io.seek(_pos)
            return getattr(self, '_m_ui32', None)

        @property
        def ul128(self):
            if hasattr(self, '_m_ul128'):
                return self._m_ul128

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_ul128 = Sh3.U16(self._io, self, self._root)
            self._io.seek(_pos)
            return getattr(self, '_m_ul128', None)

        @property
        def ul64(self):
            if hasattr(self, '_m_ul64'):
                return self._m_ul64

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_ul64 = []
            for i in range(2):
                self._m_ul64.append(self._io.read_u8le())

            self._io.seek(_pos)
            return getattr(self, '_m_ul64', None)

        @property
        def us16(self):
            if hasattr(self, '_m_us16'):
                return self._m_us16

            _pos = self._io.pos()
            self._io.seek(0)
            self._m_us16 = []
            for i in range(8):
                self._m_us16.append(self._io.read_u2le())

            self._io.seek(_pos)
            return getattr(self, '_m_us16', None)


    class U16(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(Sh3.U16, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.bytes = self._io.read_bytes(16)


        def _fetch_instances(self):
            pass


    class Vector4(KaitaiStruct):
        def __init__(self, _io, _parent=None, _root=None):
            super(Sh3.Vector4, self).__init__(_io)
            self._parent = _parent
            self._root = _root
            self._read()

        def _read(self):
            self.x = self._io.read_f4le()
            self.y = self._io.read_f4le()
            self.z = self._io.read_f4le()
            self.w = self._io.read_f4le()


        def _fetch_instances(self):
            pass



