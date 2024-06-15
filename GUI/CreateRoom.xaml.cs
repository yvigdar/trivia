using GUI.Responses;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Net.WebSockets;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace GUI
{
    /// <summary>
    /// Interaction logic for CreateRoom.xaml
    /// </summary>
    public partial class CreateRoom : Window
    {
        public CreateRoom()
        {
            InitializeComponent();
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            var request = new
            {
                roomName = name1.Text,
                maxUsers = int.Parse(name3.Text),
                answerTimeout = int.Parse(name2.Text),
                questionCount = int.Parse(name3_Copy.Text)
            };

            MainWindow.sc.SendMessage(7, request);

            var response = MainWindow.sc.ReceiveResponse<CreateRoomResponse>();

            if (response.Status == 0)
            {
                MessageBox.Show("Can't create room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);

                Menu men = new Menu();
                Close();
                men.ShowDialog();
                men.Close();
            }
            else
            {
                // Pass the roomId to the InRoom constructor
                InRoom ir = new InRoom(response.Status, true, int.Parse(name2.Text), int.Parse(name3_Copy.Text));

                Close();
                ir.ShowDialog();
                ir.Close();
            }
        }
    }
}