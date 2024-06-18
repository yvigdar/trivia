using System;
using System.Collections.Generic;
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
    /// Interaction logic for Menu.xaml
    /// </summary>
    public partial class Menu : Window
    {
        public Menu()
        {
            InitializeComponent();
        }

        private void Button2_Click(object sender, RoutedEventArgs e)
        {
            CreateRoom men = new CreateRoom();
            Close();
            men.ShowDialog();
            men.Close();
        }

        private void Button3_Click(object sender, RoutedEventArgs e)
        {
            JoinRoom men = new JoinRoom();
            Close();
            men.ShowDialog();
            men.Close();
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            Statistics s = new Statistics();
            Close();
            s.ShowDialog();
            s.Close();
        }

        private void Button1_Click(object sender, RoutedEventArgs e)
        {
            Close();
        }
    }
}
