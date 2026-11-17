# SDI-12 commands

Interface: `Serial1` at 1200 baud, 7 data bits, even parity, 1 stop bit, with the
direction pin `DIRO` (HIGH = receive, LOW = transmit).
Every response ends with `<CR><LF>`.

`a` is the sensor address (default `0`, stored in the DS28E07 EEPROM).

| Command | Name | Response | Notes |
|---|---|---|---|
| `?!` | Address query | `a` | |
| `a!` | Acknowledge active | `a` | |
| `aI!` | Identification | `a14ENG20009123456789` | `14` SDI-12 v1.4, `ENG20009` vendor, `123456` model, `789` version |
| `aAb!` | Change address | `b` | `b` must be alphanumeric; saved to EEPROM |
| `aM!` | Start measurement | `a0035` | Data ready in 3 s, 5 values |
| `aD0!` | Send data | `a+<temp>` | °C |
| `aD1!` | | `a+<humidity>` | %RH |
| `aD2!` | | `a+<pressure>` | hPa |
| `aD3!` | | `a+<gas>` | kΩ |
| `aD4!` | | `a+<light>` | lx |
| `aD5!` | | `a+<temp>+<hum>+<press>+<gas>+<light>` | All values |
| `aR0!` … `aR5!` | Continuous | Same as `aDn!` | Starts sampling every second |

If `aDn!` arrives before a measurement is ready (or none was started), the sensor replies with just `a`.

## Example session

```
> 0I!
< 014ENG20009123456789
> 0M!
< 00035
  (wait 3 s)
> 0D5!
< 0+24.31+45.20+1012.84+85.12+320.00
> 0A3!
< 3
> 3D0!
< 3+24.31
```
