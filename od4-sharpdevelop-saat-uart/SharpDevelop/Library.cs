using System;
using System.IO.Ports;

namespace MicrocontrollerProject
{
    public static class Library
    {
        public static void ConfigurePort(SerialPort port)
        {
            port.BaudRate = 9600;
            port.DataBits = 8;
            port.StopBits = StopBits.One;
            port.Parity = Parity.None;
            port.NewLine = "\n";
        }

        public static string FormatTime(DateTime time)
        {
            return time.ToString("HH:mm:ss");
        }
    }
}
