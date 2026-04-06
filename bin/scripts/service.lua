local M = { mapping = {} }

function M.setup(service_id, service)
    service.mapping = {}

    for interface_name, prototype in pairs(service.client) do
        if type(prototype) ~= "function" then goto continue end

        local interface_id <const>, priority <const>,
            reliablity <const>, channel <const> = prototype()

        service.client[interface_name] = function(...)
            if not service.client.guid then
                print(string.format("[RPC][S] no client was specified for %s", interface_name))
                return
            end

            print(string.format("[RPC][S] %s -> %d |", interface_name, service.client.guid), ...)
            require("builtin.network").call(service_id, interface_id, priority, reliablity, channel, service.client.guid, ...)
        end

        ::continue::
    end

    for interface_name, prototype in pairs(service.server) do
        if type(prototype) ~= "function" then goto continue end

        local interface_id <const>, _, _, _ = prototype()
        service.mapping[interface_id] = interface_name

        ::continue::
    end

    M.mapping[service_id] = service

    return service
end

return M
