"""Save the CSV rows a board prints over USB, adding the date and time.

    pip install pyserial
    python serial_to_csv.py COM5 log.csv
"""
import argparse
import csv
import datetime as dt
import pathlib


def record(lines, path, now=dt.datetime.now):
    """Append rows from lines to path. The board prints its own header first."""
    path = pathlib.Path(path)
    header = None
    for raw in lines:
        row = next(csv.reader([raw.decode("utf-8", "replace").strip()]), [])
        if row and row[0] == "uptime_s":
            header = row
            if not path.exists() or path.stat().st_size == 0:
                with path.open("a", newline="", encoding="utf-8") as file:
                    csv.writer(file).writerow(["time", *header])
            continue
        if header is None or len(row) != len(header):
            continue  # start-up chatter, or a row cut off by plugging in
        stamped = [now().isoformat(timespec="seconds"), *row]
        with path.open("a", newline="", encoding="utf-8") as file:
            csv.writer(file).writerow(stamped)
        print(", ".join(stamped))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("port", help="for example COM5 or /dev/ttyACM0")
    parser.add_argument("file", help="CSV file to append to")
    parser.add_argument("--baud", type=int, default=9600)
    args = parser.parse_args()
    import serial  # imported here so --help works without it

    with serial.Serial(args.port, args.baud) as port:
        try:
            record(iter(port.readline, b""), args.file)
        except KeyboardInterrupt:
            print("Stopped.")


if __name__ == "__main__":
    main()
