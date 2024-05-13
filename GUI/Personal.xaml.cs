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
    /// Interaction logic for Personal.xaml
    /// </summary>
    public partial class Personal : Window
    {
        public ObservableCollection<string> ButtonStrings { get; set; }

        public Personal()
        {
            InitializeComponent();
            DataContext = this;

            // Initialize the collection and add some strings
            ButtonStrings = new ObservableCollection<string> { "Average answer time", "", "Num of correct answers", "", "Num of total answers", "", "Num of player games", "", "Score", "" };
        }
    }
}
