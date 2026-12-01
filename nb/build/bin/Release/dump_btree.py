#!/usr/bin/env python3
"""
findstr set_cmt libbd_ettm.so.idc > uub.idc
static  main(void){del_extra_cmt(0x...,0);}
 .*	->	0);
some documentation

near microcode:
b'{"layout":{"main":{"type":"vsplit","children"

!pip install vivisect cached_property
"""
import sys
import logging
import argparse

#import hexdump

import idb
import idb.netnode

logger = logging.getLogger(__name__)

def dbtr(idbpath):
    with idb.from_file(idbpath) as db:
        cursor = db.id0.get_min()
        while True:
            ktag=''
            if cursor.key[0] == 0x2E:
                try:
                    k = idb.netnode.parse_key(cursor.key, wordsize=db.wordsize)
                except UnicodeDecodeError:
                    input(cursor.key)
                else:
                    ktag=k.tag
                    print(
                        "id: %x, tag: %s, idx: %s"
                        % (
                            k.nodeid,
                            k.tag,
                            hex(k.index) if k.index is not None else "None",
                        )
                    )
            else:
                print(cursor.key)

            sabi=bytes(cursor.value)
            print(sabi)
            if len(sabi) > 1:
                print("--")
            if ktag=='F' or ktag=='a':
                input('!!')

            try:
                cursor.next()
            except IndexError:
                break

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
    dbtr(args.idbpath)


    return 0


if __name__ == "__main__":
    sys.exit(main())
