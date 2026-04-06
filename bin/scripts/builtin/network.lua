return {
    ---@param service_id integer
    ---@param interface_id integer
    ---@param priority PacketPriority
    ---@param reliability PacketReliability
    ---@param channel PacketChannel
    ---@param guid string
    ---@param ... unknown
    call = function(service_id, interface_id, priority, reliability, channel, guid, ...) error("undefined") end,

    ---@param message_id NetMessageID
    ---@param callback fun(packet:InboundPacket)
    ---@return integer
    subscribe = function(message_id, callback) error("undefined") return 0 end,

    ---@param message_id NetMessageID
    ---@param sid integer
    unsubscribe = function(message_id, sid) error("undefined") end,

    ---@param guid1 string
    ---@param guid2 string
    create_game = function(guid1, guid2) error("undefined") end
}
