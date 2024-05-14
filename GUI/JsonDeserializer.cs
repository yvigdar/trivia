using System;
using System.Collections.Generic;
using System.Text;
using Newtonsoft.Json;

namespace GUI
{
    public class JsonDeserializer
    {
        public static T Deserialize<T>(byte[] data)
        {
            string jsonString = Encoding.UTF8.GetString(data);
            return JsonConvert.DeserializeObject<T>(jsonString, new JsonSerializerSettings
            {
                NullValueHandling = NullValueHandling.Ignore
            });

        }
    }
}
