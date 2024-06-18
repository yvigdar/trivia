using GUI.Responses;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.Intrinsics.X86;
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
    /// Interaction logic for Signup.xaml
    /// </summary>
    public partial class Signup : Window
    {
        public Signup()
        {
            InitializeComponent();
        }

        private void Button_Click(object sender, RoutedEventArgs e) {
            if (user1.Text.Length == 0 || pass1.Text.Length == 0 || email1.Text.Length == 0)
            {
                MessageBox.Show("Field cannot be empty");
                return;
            }
            if (user1.Text.Split(' ').Length > 1)
            {
                MessageBox.Show("Name cannot contain spaces");
                return;
            }
            // Send a login request
            var signupMessage = new
            {
                username = user1.Text,
                password = pass1.Text,
                email = email1.Text
            };
            MainWindow.sc.SendMessage(1, signupMessage);

            // Receive the login response
            var signupResonse = MainWindow.sc.ReceiveResponse<SignupResonse>();

            if (signupResonse.Status == 1)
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
                MessageBox.Show("Invalid username or password or email.", "Signup Failed", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

    }
}
