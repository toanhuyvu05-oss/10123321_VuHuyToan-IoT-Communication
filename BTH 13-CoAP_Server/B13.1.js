const coap = require('coap');
const server = coap.createServer();

server.on('request', (req, res) => {
  console.log('Received:', req.payload.toString());

  // CỐ TÌNH KHÔNG PHẢN HỒI ACK
  // res.end('OK');
});

server.listen(() => {
  console.log('CoAP server started');
});
