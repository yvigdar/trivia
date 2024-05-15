using GUI.Responses;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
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
    /// Interaction logic for JoinRoom.xaml
    /// </summary>
    public partial class JoinRoom : Window
    {
        public ObservableCollection<string> ButtonStrings { get; set; }
        string[] roomNames;
        string[] ids;

        public JoinRoom()
        {
            InitializeComponent();
            DataContext = this;

            MainWindow.sc.SendMessage(4, new { });

            GetRoomsResponse response = MainWindow.sc.ReceiveResponse<GetRoomsResponse>();
            roomNames = response.Rooms.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            ids = response.IDs.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            ButtonStrings = new ObservableCollection<string>(roomNames);

        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            int id = 0;

            for (int i = 0; i < ids.Length; i++)
            {
                if (roomNames[i] == ((Button)sender).Content.ToString())
                {
                    id = int.Parse(ids[i]);
                }
            }

            MessageBox.Show(id.ToString());
            MainWindow.sc.SendMessage(6, new { roomId = id });

            JoinRoomResponse response = MainWindow.sc.ReceiveResponse<JoinRoomResponse>();
            if (response.Status == 1)
            {
                InRoom ir = new InRoom();
                Close();
                ir.ShowDialog();
                ir.Close();
            }
            else
            {
                MessageBox.Show("Can't join room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);

                Menu men = new Menu();
                Close();
                men.ShowDialog();
                men.Close();
            }
        }
    }
}
