#!/usr/bin/env python3
"""Minimal DHCPDISCOVER sender: broadcasts on eth0 to port 67 and waits for an offer.
Only fields needed for the dnsmasq DHCPv4 reply path are populated.
No option 55 is sent, so dnsmasq takes its 'no requested-option list' branch
(this is what makes the OPTION_SNAME/OPTION_FILENAME option->field copies run)."""
import socket, struct

def build():
    pkt  = struct.pack('!BBBBIHH', 1, 1, 6, 0, 0x12345678, 0, 0x8000)  # op,htype,hlen,hops,xid,secs,flags
    pkt += b'\x00'*4 + b'\x00'*4 + b'\x00'*4 + b'\x00'*4              # ciaddr,yiaddr,siaddr,giaddr
    pkt += b'\x02\x00\x00\x00\x00\x01' + b'\x00'*10                     # chaddr
    pkt += b'\x00'*64 + b'\x00'*128                                     # sname,file
    pkt += b'\x63\x82\x53\x63'                                          # magic cookie
    pkt += b'\x35\x01\x01'                                              # DHCP message type = DISCOVER
    pkt += b'\xff'
    return pkt

s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
s.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)
try:
    s.setsockopt(socket.SOL_SOCKET, 25, b'eth0\0')   # SO_BINDTODEVICE
except OSError:
    pass
s.bind(('0.0.0.0', 68))
s.settimeout(2)
s.sendto(build(), ('255.255.255.255', 67))
try:
    d, a = s.recvfrom(4096)
    print('REPLY', len(d), 'from', a, 'yiaddr', '.'.join(map(str, d[16:20])))
except socket.timeout:
    print('NOREPLY')
