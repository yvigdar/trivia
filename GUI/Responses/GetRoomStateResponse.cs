using System;
using System.Collections.Generic;
using System.Linq;
using System.Security.RightsManagement;
using System.Text;
using System.Threading.Tasks;

namespace GUI.Responses
{
    internal class GetRoomStateResponse
    {
        public int Status;
        public bool HasGameBegun;
        public string Players;
        public int QuestionCount;
        public int AnswerTimeOut;
    }
}
