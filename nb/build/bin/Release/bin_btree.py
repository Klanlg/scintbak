#!/usr/bin/env python3
"""
findstr set_cmt libbd_ettm.so.idc > uub.idc
static  main(void){del_extra_cmt(0x...,0);}
 .*	->	0);
some documentation

near microcode:
b'{"layout":{"main":{"type":"vsplit","children"
!pip install vivisect cached_property
!7z a -mx=9  -ms=on arll.7z db > nul

import ida_netnode
node = ida_netnode.netnode(0xFF000000000080BF)
print(node.getblob(0,'F'))

sma:
    A\{off}
    A\_13\off{off_nxt?}
	F\_C\=off{flag?}
	D\=linkfrom
	X\=linkto
	I\_13\=nodeid{off}
	S\{off}
	S\_6\{off}
	t\_C\{off}
	W\nodeid\0
	_10\{off}

big:
	C\_25\=off{cmt}
	H\=gui settings?
	X\_9D61=mypyscript

"""
import os
import sys
import logging
import argparse

#import hexdump

import idb
import idb.netnode

logger = logging.getLogger(__name__)

def nprint(x):
    return

from ctypes import *
class dacc:
	__slots__ =('data','sz','cur','boff')
	def __init__(self,rdd=None,sta=0,sz=0):
		self.boff=sta
		if sta:
			if sz:
				rdd=rdd[sta:sta+sz]
			else:
				rdd=rdd[sta:]
		self.data=rdd
		self.sz=len(rdd)
		self.cur=0
	def read(self, kot=1,tp=c_uint,can_retv=True):
		doo=(tp*kot).from_buffer(self.data[self.cur:])
		self.cur+=sizeof(doo)
		if kot==1 and can_retv:
			return doo[0]
		return doo
	def readALLas(self,tp=c_uint):
		kot=self.sz//sizeof(tp)
		self.cur=self.sz
		return (tp*kot).from_buffer(self.data)
	def wstr_dec(self,ll):
		#'''
		hz=c_wchar_p.from_buffer(self.data[self.cur:self.cur+ll])
		ret=wstring_at(addressof(hz))
		self.cur+=ll
		return ret
		#'''
		#return self.data[self.cur:self.cur+ll].tobytes().decode('utf-16', 'surrogatepass').strip('\x00')
	def wstr(pool,ofs):
		hz=c_wchar_p.from_buffer(pool[ofs:])
		return wstring_at(addressof(hz))
		ret=pool[ofs:ofs+0x80].tobytes().split(b'\x00\x00',1)[0]
		if len(ret)&1:
			ret+=b'\x00'
		return ret.decode('utf-16', 'surrogatepass')
	def regfin(self,sz):
		self.szfin=self.cur+sz
	def setfin(self):
		self.cur=self.szfin
	def chunk(self,sta,sz):
		return self.data[sta:sta+sz]
	@property
	def cur_data(self):
		return self.data[self.cur:]

def diks_liz(droot,dikz,v):
    fout,dikz=dikz[-1],dikz[:-1]
    dcur=droot
    for dky in dikz:
        if dky in dcur:
            dcur=dcur[dky]
        else:
            dny=dict()
            dcur[dky]=dny
            dcur=dny
    if fout in dcur:
        dcur[fout].append(v)
    else:
        dcur[fout]=[v]
        
def diks_v(droot,dikz,v):
    fout,dikz=dikz[-1],dikz[:-1]
    dcur=droot
    for dky in dikz:
        if dky in dcur:
            dcur=dcur[dky]
        else:
            dny=dict()
            dcur[dky]=dny
            dcur=dny
    while fout in dcur:
        fout='!'+str(fout)
    dcur[fout]=v

def dik_liz(d,k,v):
    if k in d:
        d[k].append(v)
    else:
        d[k]=[v]

import pickle
import lzma

def pklxzload(fna):
  with lzma.open(fna,'rb') as fpkl:
    zuma=pickle.load(fpkl)
  return zuma
def komp(fna='objlink.pkl'):
    my_filters = [{"id": lzma.FILTER_LZMA2, "preset": 9 | lzma.PRESET_EXTREME},]
    with open(fna, 'rb') as pkll:
        data = pkll.read()
    with lzma.open(fna+".xz", "w",filters=my_filters) as f:
        f.write(data)

'''
    if dky >= 0xff00000000000000:
        dky='_%X'%(dky&0xffffffff)
'''

class d_pkl:
    nids=dict()
    k8toky=dict()   #('A','$N','d','I','H')
    def id2ng(v):
        return v
    def cbnk(k):
        ktag=k.tag
        fout=k.nodeid
        if k.index is not None:
            ktag=[ktag,fout]
            fout=k.index
        else:
            ktag=[ktag]
        return ktag, fout
    def ouut(sabi,ktag,fout):
        if not ktag:
            ktag=['$N']
        ktag=tuple(ktag+[fout])
        if len(sabi)==8 and ktag[0]!='N':
            tv=(c_uint64*1).from_buffer(sabi)[0]
            dik_liz(d_pkl.k8toky,tv,ktag)
        sabi=bytes(sabi)
        diks_v(d_pkl.nids,ktag,sabi)
    def fin():
          with open('objlink.pkl', 'wb') as handle:
            pickle.dump((d_pkl.nids,d_pkl.k8toky), handle ,protocol=pickle.HIGHEST_PROTOCOL)

class d_dir:
    def id2ng(v):
        if v> 0xff000000:
            return '_%X'%(v&0xffffffff)
        return '%X'%v
    def fin():
        return
    def cbnk(k):
        ktag=k.tag
        fout=d_dir.id2ng(k.nodeid)
        if k.index is not None:
            ktag+='/'+fout
            fout=d_dir.id2ng(k.index)
        return ktag, fout
        
    def ouut(sabi,ktag,fout):
        sabi=bytes(sabi)
        if ktag:
          ktag='db/'+ktag
          if len(sabi) < 10:
            ktag='x'+ktag
          if not os.path.exists(ktag):
              os.makedirs(ktag)
          fout1=ktag+'/'+fout
          if os.path.exists(fout1):
            fout1=ktag+'/!'+fout
          with open(fout1,'wb') as f:
              f.write(sabi)
        else:
          dsabi=fout
          if dsabi.startswith('N'):
            with open('xdb/_/'+dsabi[1:128].replace('/','!').replace('\\','!'),'wb') as f:
              f.write(sabi)
          else:
            print(sabi)
            input(dsabi)
dfc=d_dir
def dbtree(idbpath):
    os.makedirs('xdb/_', exist_ok=True)
    with idb.from_file(idbpath) as db:
        cursor = db.id0.get_min()
        while True:
            ktag=''
            if cursor.key[0] == 0x2E:
                try:
                    k = idb.netnode.parse_key(cursor.key, wordsize=db.wordsize)
                except UnicodeDecodeError:
                    print('yuuni')
                    input(cursor.key)
                else:
                    ktag, fout=dfc.cbnk(k)

                    '''
                    nprint(
                        "id: %x, tag: %s, idx: %s"
                        % (
                            k.nodeid,
                            k.tag,
                            hex(k.index) if k.index is not None else "None",
                        )
                    )
                    '''
            else:
                fout=bytes(cursor.key).decode()


            sabi=cursor.value
            dfc.ouut(sabi,ktag,fout)



            try:
                cursor.next()
            except IndexError:
                break

    dfc.fin()

def main(argv=None):
    if argv is None:
        argv = sys.argv[1:]

    parser = argparse.ArgumentParser(description="Dump an IDB B-tree to a textual representation.")
    parser.add_argument("idbpath", type=str, help="Path to input idb file")
    parser.add_argument("-v", "--verbose", action="store_true", help="Enable debug logging")
    parser.add_argument("-q", "--quiet", action="store_true", help="Disable all output but errors")
    args = parser.parse_args(args=argv)

    if args.verbose:
        logging.basicConfig(level=logging.DEBUG)
        logging.getLogger().setLevel(logging.DEBUG)
    elif args.quiet:
        logging.basicConfig(level=logging.ERROR)
        logging.getLogger().setLevel(logging.ERROR)
    else:
        logging.basicConfig(level=logging.INFO)
        logging.getLogger().setLevel(logging.INFO)
    dbtree(args.idbpath)
    return 0


if __name__ == "__main__":
    sys.exit(main())
