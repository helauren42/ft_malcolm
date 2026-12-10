#!/usr/bin/env bash
# Argument parsing tests. A case fails parsing if the output contains "Error".

BIN=./ft_malcolm
IP=10.0.0.1
MAC=aa:bb:cc:dd:ee:ff
pass=0
fail=0

make -s || exit 1

# expect <ok|err> <source_ip> <source_mac> <target_ip> <target_mac>
expect() {
  local want=$1
  shift
  local out got
  out=$("$BIN" "$@" 2>&1)
  if [[ $out == *Error* ]]; then got=err; else got=ok; fi
  if [[ $got == "$want" ]]; then
    ((pass++))
  else
    ((fail++))
    printf 'FAIL want=%s got=%s args=(%s)\n  output: %s\n' "$want" "$got" "$*" "$out"
  fi
}

bad_ips=(
  ""
  "1.2.3"
  "1.2.3.4.5"
  "256.0.0.1"
  "1.2.3.256"
  "1..2.3"
  ".1.2.3.4"
  "1.2.3.4."
  "1.2.3.-4"
  "a.b.c.d"
  "1.2.3.4a"
  " 1.2.3.4"
  "1.2.3.4 "
  "1.2.3.1111"
  "10.11.11.1111"
  "...."
  "0x7f.0.0.1"
  "127.1"
  "2130706433"
)

bad_macs=(
  ""
  "aa:bb:cc:dd:ee"
  "aa:bb:cc:dd:ee:ff:"
  "aa:bb:cc:dd:ee:ff:00"
  "aaa:bb:cc:dd:ee:ff"
  "aa:bb:cc:dd:ee:f"
  "a:b:c:d:e:f"
  "aa:bb:cc:dd:ee:fg"
  "gg:bb:cc:dd:ee:ff"
  "aa-bb-cc-dd-ee-ff"
  "aa.bb.cc.dd.ee.ff"
  "aabb.ccdd.eeff"
  "aabbccddeeff"
  "aa:bb:cc:dd:ee:ff "
  " aa:bb:cc:dd:ee:ff"
  "aa::bb:cc:dd:ee:f"
  "aa:bb:cc:dd:ee;ff"
)

good_ips=("0.0.0.0" "10.0.0.1" "192.168.1.255" "255.255.255.255" "10.12.255.255")
good_macs=("aa:bb:cc:dd:ee:ff" "AA:BB:CC:DD:EE:FF" "00:11:22:33:44:55" "ff:bb:ff:ff:ee:ff" "10:dd:b1:Aa:bB:0c")

for ip in "${bad_ips[@]}"; do
  expect err "$ip" "$MAC" "$IP" "$MAC"
  expect err "$IP" "$MAC" "$ip" "$MAC"
done

for mac in "${bad_macs[@]}"; do
  expect err "$IP" "$mac" "$IP" "$MAC"
  expect err "$IP" "$MAC" "$IP" "$mac"
done

for ip in "${good_ips[@]}"; do
  expect ok "$ip" "$MAC" "$ip" "$MAC"
done

for mac in "${good_macs[@]}"; do
  expect ok "$IP" "$mac" "$IP" "$mac"
done

# wrong argument count
for args in "" "$IP" "$IP $MAC $IP" "$IP $MAC $IP $MAC extra"; do
  # shellcheck disable=SC2086
  expect err $args
done

printf '%d passed, %d failed\n' "$pass" "$fail"
((fail == 0))
