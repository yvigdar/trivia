using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;

namespace GUI
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>


    public partial class MainWindow : Window
    {
        public static ServerConnector sc = new ServerConnector();
        public static string Username { get; set; }

        public MainWindow()
        {
            InitializeComponent();
            sc.Connect();
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            Login log = new Login();
            Close();
            log.ShowDialog();
            
            log.Close();

        }

        private void Button1_Click(object sender, RoutedEventArgs e)
        {
            Signup log = new Signup();
            Close();
            log.ShowDialog();

            log.Close();
        }
    }
}