/*
7. ÖDEV - SHARPDEVELOP TARAFI
Sonuç:
- COM bağlantısı açılır/kapatılır.
- Saat ve 3 karakter mesaj TM4C123'e gönderilir.
- TM4C123'ten saat, ADC ve buton bilgisi alınır.
*/

using System;
using System.Drawing;
using System.IO.Ports;
using System.Windows.Forms;

namespace MicrocontrollerProject
{
    public class MainForm : Form
    {
        SerialPort serialPort1 = new SerialPort();

        TextBox txtPort = new TextBox();
        TextBox txtTimeIn = new TextBox();
        TextBox txtMsgIn = new TextBox();
        TextBox txtTimeOut = new TextBox();
        TextBox txtAdcOut = new TextBox();
        TextBox txtStatus = new TextBox();

        Button btnConnect = new Button();
        Button btnSyncTime = new Button();
        Button btnUpdateDisplay = new Button();

        public MainForm()
        {
            Text = "Microcontroller Project";
            Size = new Size(430, 310);

            Library.ConfigurePort(serialPort1);
            serialPort1.DataReceived += SerialPort1DataReceived;

            txtPort.SetBounds(20, 20, 100, 25);
            txtPort.Text = "COM3";

            btnConnect.SetBounds(150, 20, 120, 25);
            btnConnect.Text = "Start";
            btnConnect.Click += BtnConnectClick;

            txtTimeIn.SetBounds(20, 65, 100, 25);
            txtTimeIn.Text = Library.FormatTime(DateTime.Now);

            btnSyncTime.SetBounds(150, 65, 120, 25);
            btnSyncTime.Text = "Sync Time";
            btnSyncTime.Click += BtnSyncTimeClick;

            txtMsgIn.SetBounds(20, 105, 100, 25);

            btnUpdateDisplay.SetBounds(150, 105, 120, 25);
            btnUpdateDisplay.Text = "Send Msg";
            btnUpdateDisplay.Click += BtnUpdateDisplayClick;

            txtTimeOut.SetBounds(20, 165, 100, 25);
            txtAdcOut.SetBounds(150, 165, 100, 25);
            txtStatus.SetBounds(280, 165, 100, 25);

            Controls.Add(txtPort);
            Controls.Add(btnConnect);
            Controls.Add(txtTimeIn);
            Controls.Add(btnSyncTime);
            Controls.Add(txtMsgIn);
            Controls.Add(btnUpdateDisplay);
            Controls.Add(txtTimeOut);
            Controls.Add(txtAdcOut);
            Controls.Add(txtStatus);
        }

        void BtnConnectClick(object sender, EventArgs e)
        {
            try
            {
                if(!serialPort1.IsOpen)
                {
                    serialPort1.PortName = txtPort.Text;
                    serialPort1.Open();

                    btnConnect.Text = "Stop";
                    btnConnect.BackColor = Color.LightGreen;
                }
                else
                {
                    serialPort1.Close();

                    btnConnect.Text = "Start";
                    btnConnect.BackColor = Color.LightGray;
                }
            }
            catch
            {
                MessageBox.Show("Port Hatası! COM numarasını kontrol edin.");
            }
        }

        void BtnSyncTimeClick(object sender, EventArgs e)
        {
            if(serialPort1.IsOpen)
                serialPort1.Write("S" + txtTimeIn.Text);
        }

        void BtnUpdateDisplayClick(object sender, EventArgs e)
        {
            if(!serialPort1.IsOpen)
            {
                MessageBox.Show("Please connect first!");
                return;
            }

            string msg = txtMsgIn.Text;

            if(msg.Length > 3)
                msg = msg.Substring(0, 3);

            while(msg.Length < 3)
                msg += " ";

            serialPort1.Write("M" + msg);
        }

        void SerialPort1DataReceived(object sender,
                                     SerialDataReceivedEventArgs e)
        {
            try
            {
                string data = serialPort1.ReadLine();
                string[] parts = data.Split(';');

                if(parts.Length == 3)
                {
                    Invoke(new MethodInvoker(delegate
                    {
                        txtTimeOut.Text = parts[0];
                        txtAdcOut.Text = parts[1];

                        txtStatus.Text =
                            (parts[2].Trim() == "1")
                            ? "Pressed"
                            : "Released";
                    }));
                }
            }
            catch {}
        }

        protected override void OnFormClosing(FormClosingEventArgs e)
        {
            if(serialPort1.IsOpen)
                serialPort1.Close();

            base.OnFormClosing(e);
        }

        [STAThread]
        static void Main()
        {
            Application.EnableVisualStyles();
            Application.Run(new MainForm());
        }
    }
}
