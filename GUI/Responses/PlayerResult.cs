using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace GUI.Responses
{
    public class PlayerResult
    {
        public string Username { get; set; }
        public int CorrectAnswerCount { get; set; }
        public int WrongAnswerCount { get; set; }
        public int AverageAnswerTime { get; set; }
    }
}
