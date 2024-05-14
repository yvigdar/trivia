using System;
using System.Collections.Generic;
using System.Text;
using Newtonsoft.Json;


namespace GUI
{
    public class JsonSerializer
    {
        public static byte[] Serialize(object data)
        {
            string jsonString = JsonConvert.SerializeObject(data, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore
            });
            return Encoding.UTF8.GetBytes(jsonString);
        }
    }
}
