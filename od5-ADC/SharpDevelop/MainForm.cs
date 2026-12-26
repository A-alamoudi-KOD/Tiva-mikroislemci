/*
- Odev 4 & 5 (SharpDevelop)
- Sonuc: 9600 baud ile # saat, * alt satir gonderimi ve gelen veri okuma
- Platform: C# Windows Forms (SharpDevelop)
 */

using System;
using System.Collections.Generic;
using System.Drawing;
using System.Windows.Forms;

	namespace uart
	{
	/// <summary>
	/// Description of MainForm.
	/// </summary>
	public partial class MainForm : Form
	{
	string gelenveri;
	
	public MainForm()
	{
	//
	// The InitializeComponent() call is required for Windows Forms designer support.
	//
	InitializeComponent();
	//
	// TODO: Add constructor code after the InitializeComponent() call.
	//
	}
	void Button1Click(object sender, EventArgs e)
	{
	if(serialPort1.IsOpen==false)
	{
	serialPort1.PortName = textBoxcomno.Text;
	serialPort1.BaudRate = Convert.ToInt32(textBoxbaudrate.Text);
	serialPort1.Open();
	}
	}
	void BTNPORTKAPATClick(object sender, EventArgs e)
	{
	if(serialPort1.IsOpen==true)
	{
	serialPort1.Close();
	}
	}
	void ButtonmikroyagonderClick(object sender, EventArgs e)
	{
	if (serialPort1.IsOpen && !string.IsNullOrEmpty(textBoxgidecekveri.Text))
	{
	serialPort1.Write("*" + textBoxgidecekveri.Text + "\n");
	}
	}
	void SerialPort1DataReceived(object sender, System.IO.Ports.SerialDataReceivedEventArgs e)
	{
	gelenveri = serialPort1.ReadLine();
	this.Invoke(new EventHandler(displaytext));
	}
	void displaytext(object sender, EventArgs e)
	{
	textBoxgelenveri.Text = gelenveri;
	}
	void Button1saatgonderClick(object sender, EventArgs e)
	{
	if (serialPort1.IsOpen && !string.IsNullOrEmpty(textBoxSaat.Text))
	{
	serialPort1.Write("#" + textBoxSaat.Text + "\n");
	}
	}
	void ButtonWindowsSaatClick(object sender, EventArgs e)
	{
	if (serialPort1.IsOpen)
	{
	string nowTime = DateTime.Now.ToString("HH:mm:ss");
	serialPort1.Write("#" + nowTime + "\n");
	}
	}
	}
	}