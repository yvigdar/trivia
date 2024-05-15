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
    /// Interaction logic for Login.xaml
    /// </summary>
    public partial class Login : Window
    {

        public Login()
        {
            InitializeComponent();
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            // Send a login request
            var loginMessage = new
            {
                username = user1.Text,
                password = pass1.Text
            };
            MainWindow.sc.SendMessage(2, loginMessage);

            // Receive the login response
            var loginResponse = MainWindow.sc.ReceiveResponse<LoginResponse>();

            if (loginResponse.Status == 1)
            {
                MainWindow.Username = user1.Text;
                // Login successful, navigate to the Menu window
                Menu men = new Menu();
                Close();
                men.ShowDialog();
                men.Close();
            }
            else
            {
                // Login failed, display an error message
                MessageBox.Show("Invalid username or password.", "Login Failed", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

    }
}
