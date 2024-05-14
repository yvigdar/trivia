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

        public JoinRoom()
        {
            InitializeComponent();
            DataContext = this;

            MainWindow.sc.SendMessage(4, new { });

            GetRoomsResponse response = MainWindow.sc.ReceiveResponse<GetRoomsResponse>();

            foreach(var item in response.rooms)
            {
                MessageBox.Show(item.Name);
            }

            // Initialize the collection and add some strings
            ButtonStrings = new ObservableCollection<string> { "Button 1", "Button 2", "Button 3" };
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            Button clickedButton = (Button)sender;
            string buttonText = clickedButton.Content.ToString();
            MessageBox.Show($"Button '{buttonText}' was clicked!");
        }
    }
}
